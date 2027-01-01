/* rio_game.c -- stage 2: Gangstar Rio's boot order and the Java it calls.
 * Order and answers follow MetalSyntax/Gangstar-Rio-vita. MIT. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <switch.h>

#include "gw.h"
#include "config.h"
#include "dcr_config.h"
#include "error.h"
#include "gl_layer.h"
#include "dcr_path.h"
#include "rt_applet.h"
#include "rt_window.h"
#include "util.h"

#define PKG "com.gameloft.android.ANMP.GloftG4HM"
#define SYM "Java_com_gameloft_android_ANMP_GloftG4HM_GL2JNILib_"
#define DATA "/sdcard/gameloft/games/gangstar/"

void *b_eglGetDisplay(void *native);
unsigned b_eglInitialize(void *d, int *maj, int *min);
unsigned b_eglChooseConfig(void *d, const int *attrs, void **cfgs, int cap, int *num);
void *b_eglCreateWindowSurface(void *d, void *cfg, void *win, const int *attrs);
void *b_eglCreateContext(void *d, void *cfg, void *share, const int *attrs);
unsigned b_eglMakeCurrent(void *d, void *draw, void *read, void *ctx);
unsigned b_eglSwapBuffers(void *d, void *s);
int b_eglGetError(void);

static void *fn(const char *name) {
  void *f = (void *)gw_engine_sym(name);
  if (!f)
    fatal_error("Missing symbol: %s", name);
  return f;
}

static jvalue obj(void *p) { return jv_l(p); }

static JObj *read_resource(const char *name) {
  char path[512];
  const char *dirs[] = {DATA, DATA "data/"};
  uint8_t *buf = NULL;
  size_t len = 0;
  for (int i = 0; i < 2 && !buf; i++) {
    snprintf(path, sizeof path, "%s%s", dirs[i], name);
    /* the game folder, seen from the current directory */
    FILE *f = fopen(path + strlen("/sdcard/"), "rb");
    if (!f)
      continue;
    fseek(f, 0, SEEK_END);
    len = (size_t)ftell(f);
    fseek(f, 0, SEEK_SET);
    buf = malloc(len ? len : 1);
    if (buf && fread(buf, 1, len, f) != len) {
      free(buf);
      buf = NULL;
    }
    fclose(f);
  }
  const char *entries[] = {"%s", "res/raw/%s", "assets/%s"};
  for (int i = 0; i < 3 && !buf; i++) {
    snprintf(path, sizeof path, entries[i], name);
    buf = gw_apk_read(path, &len);
  }
  if (!buf) {
    debugPrintf("[rio] getResource(%s): not found\n", name);
    return NULL;
  }
  JObj *a = jni_array('B', (jsize)len);
  memcpy(a->a.data, buf, len);
  free(buf);
  return a;
}

/* Every Java call passes here first. 0: left to the runtime's tables. */
int port_jni_invoke(JObj *self, JMethod *m, const jvalue *a, jvalue *out) {
  const char *n = m->name;
  *out = jv_none();
  static int logged;
  if (logged < 200) {
    logged++;
    debugPrintf("[rio] java: %s %s\n", n, m->sig);
  }
  if (!strcmp(n, "getResource"))
    *out = obj(read_resource(jni_utf(a[0].l)));
  else if (!strcmp(n, "setupPaths")) {
    void (*set)(void *, void *, void *, void *, void *) = fn(SYM "setPaths");
    set(g_jni_env, jni_class("com/gameloft/android/ANMP/GloftG4HM/GL2JNILib")->obj,
        jni_str(DATA "data/"), jni_str(DATA "saves/"), jni_str(DATA "temp/"));
  } else if (!strcmp(n, "getObbFileName"))
    *out = obj(jni_str(DATA "main.12030." PKG ".obb"));
  else if (!strcmp(n, "getObbPatchFileName"))
    *out = obj(jni_str(DATA "patch.12221." PKG ".obb"));
  else if (!strcmp(n, "getSaveFolder"))
    *out = obj(jni_str(DATA "saves/"));
  else if (!strcmp(n, "getPackage"))
    *out = obj(jni_str(PKG));
  else if (!strcmp(n, "getVersion"))
    *out = obj(jni_str("1.2.2b"));
  else if (!strcmp(n, "getPreferenceString"))
    *out = obj(jni_str(""));
  else if (!strcmp(n, "getPhoneModel") || !strcmp(n, "getPhoneManufacturer") || !strcmp(n, "getUserAgent"))
    *out = obj(jni_str("Switch"));
  else if (!strcmp(n, "getPhoneFW"))
    *out = obj(jni_str("4.4"));
  else if (!strcmp(n, "getIMEI") || !strcmp(n, "getDeviceId") || !strcmp(n, "getIdentifier"))
    *out = obj(jni_str("000000000000000"));
  else if (!strcmp(n, "getHDIDFV") || !strcmp(n, "getMac"))
    *out = obj(jni_str("00"));
  else if (!strcmp(n, "IsPowerAConnected"))
    *out = jv_i(1);
  else if (!strcmp(n, "CheckDoneAcceptPP"))
    *out = jv_z(1);
  else if (!strcmp(n, "setCurrentContext"))
    *out = jv_z(a[0].i == 0);
  else if (!strcmp(n, "GetMemoryInfo"))
    *out = jv_f(256.0f);
  else
    return 0;
  return 1;
}

static void gl_up(void **dpy, void **surf) {
  int w, h, n = 0, maj, min;
  dcr_window_set_size(1280, 720);
  dcr_window_size(&w, &h);
  /* EGL: ES2 window, RGBA8, depth 24, stencil 8 */
  const int attrs[] = {0x3040, 0x0004, 0x3033, 0x0004, 0x3024, 8, 0x3023, 8, 0x3022, 8,
                       0x3025, 24, 0x3026, 8, 0x3038};
  const int ctx_attrs[] = {0x3098, 2, 0x3038};
  void *cfg = NULL;
  *dpy = b_eglGetDisplay(NULL);
  if (!*dpy || !b_eglInitialize(*dpy, &maj, &min) || !b_eglChooseConfig(*dpy, attrs, &cfg, 1, &n) || n < 1)
    fatal_error("EGL setup failed (0x%x).", b_eglGetError());
  void *ctx = b_eglCreateContext(*dpy, cfg, NULL, ctx_attrs);
  *surf = b_eglCreateWindowSurface(*dpy, cfg, nwindowGetDefault(), NULL);
  if (!ctx || !*surf || !b_eglMakeCurrent(*dpy, *surf, *surf, ctx))
    fatal_error("No OpenGL ES 2 context (0x%x).", b_eglGetError());
  debugPrintf("[rio] EGL %d.%d: OpenGL ES 2, %dx%d\n", maj, min, w, h);
}

/* ---------------- controllers (the console's touch screen is not needed) */
typedef void (*TouchFn)(void *, void *, int, int, int, int);
typedef void (*KeyFn)(void *, void *, int, int);
typedef void (*StickFn)(void *, void *, float, float);
static TouchFn g_touch;
static KeyFn g_key;
static StickFn g_rstick;
static PadState g_pad;
static int g_cursor = 1; /* start in cursor mode, for the menus */
static float g_cx = 640, g_cy = 360;
static int g_down, g_walk;

static void pad_init(void) {
  g_touch = (TouchFn)fn(SYM "touchEvent");
  g_key = (KeyFn)fn(SYM "keyEvent");
  g_rstick = (StickFn)fn(SYM "nativeSetPowerARightJoystick");
  padConfigureInput(1, HidNpadStyleSet_NpadStandard);
  padInitializeDefault(&g_pad);
  debugPrintf("[rio] Switch controls: A=action B=back/brake X=target Y=special "
              "L/R=shoulders ZL/ZR=zoom L3=cursor-mode +/-=pause/radio\n");
}

static float axis(int v) { return v > -7000 && v < 7000 ? 0.0f : v / 32767.0f; }

/* Rio exposes its own world streaming helpers. Calling PreloadTextures after
 * Application reports the map as loaded warms the same texture cache the
 * Android build uses, instead of guessing asset names or duplicating OBB data.
 * It is deliberately one-shot: the call can take a while, but it removes the
 * repeated first-seen texture stalls during gameplay. */
static void preload_world_textures(void) {
  static int done;
  if (done || !dcr_config()->preload_textures)
    return;
  int (*loaded)(void) = (int (*)(void))gw_engine_sym("_ZN11Application12isGameLoadedEv");
  if (!loaded || !loaded())
    return;
  void (*preload)(void) = (void (*)(void))gw_engine_sym("_Z15PreloadTexturesv");
  void (*update_far)(void) = (void (*)(void))gw_engine_sym("_Z22UpdateFarPlaneDistancev");
  float (*hi_far)(void) = (float (*)(void))gw_engine_sym("_Z24GetHiResFarPlaneDistancev");
  float (*lo_far)(void) = (float (*)(void))gw_engine_sym("_Z25GetLowResFarDistancev");
  if (!preload) {
    debugPrintf("[rio] PreloadTextures is not exported; texture preload unavailable\n");
    done = 1;
    return;
  }
  debugPrintf("[rio] preloading world textures (far distances %.1f/%.1f)\n",
              hi_far ? (double)hi_far() : -1.0, lo_far ? (double)lo_far() : -1.0);
  preload();
  if (update_far)
    update_far();
  debugPrintf("[rio] world texture preload complete\n");
  done = 1;
}

/* B is the Android BACK key in menus. In gameplay it is reserved for the
 * driving brake event below, so it must not also reach keyEvent there. */
static void cursor_back_poll(void *cls, u64 down, u64 up) {
  if (!g_cursor)
    return;
  if (down & HidNpadButton_B)
    g_key(g_jni_env, cls, 4, 1); /* KEYCODE_BACK / Circle */
  if (up & HidNpadButton_B)
    g_key(g_jni_env, cls, 4, 0);
}

/* B brakes while driving: the game's own pedal event, EvUpDownStickMove */
static void brake_poll(int want) {
  static struct { uint32_t vt; int type; uint8_t accel; uint8_t pad[3]; float force; } ev;
  static void *(*events)(void);
  static void (*raise_ev)(void *, const void *);
  static int (*loaded)(void), (*driving)(void *);
  static void **player;
  static int braking;
  if (!events) {
    events = fn("_ZN12EventManager11getInstanceEv");
    raise_ev = fn("_ZN12EventManager5raiseERK6IEvent");
    loaded = fn("_ZN11Application12isGameLoadedEv");
    driving = fn("_ZNK9Character9isDrivingEv");
    player = fn("_ZN6Player8s_playerE");
    ev.vt = (uint32_t)(uintptr_t)fn("_ZTV17EvUpDownStickMove") + 8;
    ev.type = 11;
  }
  const int on = want && loaded() && *player && driving(*player);
  if (on == braking)
    return;
  braking = on;
  ev.force = on ? 1.0f : 0.0f;
  raise_ev(events(), &ev);
  debugPrintf("[rio] brake %d\n", on);
}

/* Minus (Select) while driving: next radio station */
static void radio_next(void) {
  int (*loaded)(void) = fn("_ZN11Application12isGameLoadedEv");
  int (*driving)(void *) = fn("_ZNK9Character9isDrivingEv");
  void **player = fn("_ZN6Player8s_playerE");
  if (!loaded() || !*player || !driving(*player))
    return;
  void *(*sound)(void) = fn("_ZN12SoundManager11getInstanceEv");
  void (*next)(void *) = fn("_ZN12SoundManager16nextRadioStationEv");
  next(sound());
  debugPrintf("[rio] next radio station\n");
}

static void pad_poll(void *cls) {
  static const struct { u64 btn; int code; } map[] = {
      {HidNpadButton_Up, 19},    {HidNpadButton_Down, 20},  {HidNpadButton_Left, 21},
      {HidNpadButton_Right, 22}, {0, 0} /* B: the brake, below */,     {HidNpadButton_A, 23},
      {HidNpadButton_Y, 100},     {HidNpadButton_X, 99},    {HidNpadButton_L, 102},
      {HidNpadButton_R, 103},    {HidNpadButton_ZL, 104},   {HidNpadButton_ZR, 105},
      {HidNpadButton_Plus, 108}, {0, 0} /* Minus: the radio, below */};
  padUpdate(&g_pad);
  const u64 held = padGetButtons(&g_pad), down = padGetButtonsDown(&g_pad), up = padGetButtonsUp(&g_pad);
  const HidAnalogStickState l = padGetStickPos(&g_pad, 0), r = padGetStickPos(&g_pad, 1);
  const float lx = axis(l.x), ly = -axis(l.y), rx = axis(r.x), ry = -axis(r.y);

  /* ZL/ZR are Android L2/R2. The old port consumed ZL as the cursor-mode
   * switch, so the minimap tutorial's zoom controls never reached the game.
   * L-stick click now switches cursor/game mode, leaving both triggers free. */
  if (down & HidNpadButton_StickL) {
    if (g_down) g_touch(g_jni_env, cls, 0, (int)g_cx, (int)g_cy, 0);
    if (g_walk) g_touch(g_jni_env, cls, 3, 180, 180, 4);
    g_down = g_walk = 0;
    g_cursor = !g_cursor;
    debugPrintf("[rio] cursor mode %d (L-stick click)\n", g_cursor);
  }

  for (unsigned i = 0; i < sizeof map / sizeof map[0]; i++) {
    /* In cursor mode A/B are touch actions and triggers have no menu use.
     * B is handled as Android BACK just below. */
    if (g_cursor && (map[i].btn & (HidNpadButton_A | HidNpadButton_B | HidNpadButton_ZL |
                                   HidNpadButton_ZR)))
      continue;
    if (down & map[i].btn) g_key(g_jni_env, cls, map[i].code, 1);
    if (up & map[i].btn) g_key(g_jni_env, cls, map[i].code, 0);
  }

  cursor_back_poll(cls, down, up);
  if (!g_cursor && (down & HidNpadButton_Minus))
    radio_next();
  brake_poll(!g_cursor && (held & HidNpadButton_B));

  if (g_cursor) {
    const float ox = g_cx, oy = g_cy;
    g_cx += lx * 14;
    g_cy += ly * 14;
    g_cx = g_cx < 0 ? 0 : g_cx > 1279 ? 1279 : g_cx;
    g_cy = g_cy < 0 ? 0 : g_cy > 719 ? 719 : g_cy;
    const int press = (held & HidNpadButton_A) != 0;
    if (press && !g_down) g_touch(g_jni_env, cls, 1, (int)g_cx, (int)g_cy, 0);
    else if (!press && g_down) g_touch(g_jni_env, cls, 0, (int)g_cx, (int)g_cy, 0);
    else if (press && (ox != g_cx || oy != g_cy)) g_touch(g_jni_env, cls, 2, (int)g_cx, (int)g_cy, 0);
    g_down = press;
  } else {
    /* left stick: the Xperia Play pad (360x360, actions 3 up / 4 down / 5 move) */
    if (lx != 0 || ly != 0) {
      if (!g_walk) g_touch(g_jni_env, cls, 4, 180, 180, 4);
      g_touch(g_jni_env, cls, 5, 180 + (int)(lx * 150), 180 - (int)(ly * 150), 4);
      g_walk = 1;
    } else if (g_walk) {
      g_touch(g_jni_env, cls, 3, 180, 180, 4);
      g_walk = 0;
    }
    static int (*loaded)(void);
    static void (*camera)(void *, int, int); /* Application::powerA_MoveCamera */
    static void **app;
    static int moving;
    if (!camera) {
      loaded = fn("_ZN11Application12isGameLoadedEv");
      app = fn("_ZN11Application13s_applicationE");
      camera = fn("_ZN11Application17powerA_MoveCameraEii");
    }
    const int dx = (int)(rx * 12), dy = (int)(ry * 12);
    if ((dx || dy || moving) && loaded() && *app)
      camera(*app, dx, dy);
    moving = dx || dy;
  }
}

/* a small square drawn with scissor + clear; the GL state is put back */
static void cursor_draw(void) {
  if (!g_cursor)
    return;
  void (*enable)(unsigned) = (void *)dcr_gl_lookup("glEnable");
  void (*disable)(unsigned) = (void *)dcr_gl_lookup("glDisable");
  unsigned char (*enabled)(unsigned) = (void *)dcr_gl_lookup("glIsEnabled");
  void (*geti)(unsigned, int *) = (void *)dcr_gl_lookup("glGetIntegerv");
  void (*getf)(unsigned, float *) = (void *)dcr_gl_lookup("glGetFloatv");
  void (*scissor)(int, int, int, int) = (void *)dcr_gl_lookup("glScissor");
  void (*color)(float, float, float, float) = (void *)dcr_gl_lookup("glClearColor");
  void (*clear)(unsigned) = (void *)dcr_gl_lookup("glClear");
  const int was = enabled(0x0C11);
  int box[4];
  float old[4];
  geti(0x0C10, box);
  getf(0x0C22, old);
  enable(0x0C11);
  scissor((int)g_cx - 6, 719 - (int)g_cy - 6, 12, 12);
  color(1, 1, 0, 1);
  clear(0x4000);
  color(old[0], old[1], old[2], old[3]);
  scissor(box[0], box[1], box[2], box[3]);
  if (!was)
    disable(0x0C11);
}

/* CCpuTaskHandler::run(manager, block), rewritten from the 1.2.2b code with one
 * change: a queued task whose object is no longer valid is skipped and logged
 * instead of being called. */
static uintptr_t g_base;
static int guarded_run(uint32_t *h, void *mgr, int block) {
  void (*dispatch)(void *, void *, int) = (void *)(g_base + 0x81e8d8);
  int (*keep)(void *, void *) = (void *)(g_base + 0x81e868);
  int (*pending)(void *) = (void *)(g_base + 0x81e870);
  dispatch(mgr, h, block);
  uint32_t *task = (uint32_t *)h[4];
  if (task) {
    const uint32_t *vt = (const uint32_t *)task[0];
    const uintptr_t v = (uintptr_t)vt;
    const int vt_ok = v >= g_base && v < g_base + 0x1080000 && !(v & 3);
    if (vt_ok && vt[4] >= g_base && vt[4] < g_base + 0xe283b4) {
      const int del = *((uint8_t *)task + 0x2c);
      ((void (*)(void *))vt[4])(task);
      uint32_t *t = (uint32_t *)h[4];
      if (del && t)
        ((void (*)(void *))((uint32_t *)t[0])[1])(t);
    } else {
      static int n;
      if (n++ < 40)
        debugPrintf("[rio] bad task %p vtable %p (lib+0x%x) run %p\n", task, vt,
                    vt_ok ? (unsigned)(v - g_base) : 0u, vt_ok ? (void *)vt[4] : NULL);
    }
    h[4] = 0;
  }
  const int quit = (int)h[5];
  if (quit == 1)
    return pending(mgr) ? keep(mgr, h) : 0;
  if (quit == 2 || quit == 3)
    return 0;
  if (!keep(mgr, h))
    return 0;
  return h[3] <= 1 ? (int)(1 - h[3]) : 0;
}

static void guard_tasks(void) {
  uint32_t *run = fn("_ZN6glitch4task15CCpuTaskHandler3runERNS0_12CTaskManagerEb");
  g_base = (uintptr_t)run - 0x81e388;
  if (!gw_engine_write_word(run, 0xe51ff004u) || /* ldr pc, [pc, #-4] */
      !gw_engine_write_word(run + 1, (uint32_t)(uintptr_t)guarded_run))
    fatal_error("Could not patch the task runner.");
  debugPrintf("[rio] task runner guarded\n");
}

/* The engine puts "../Documents" in front of the absolute paths it is given:
 * "../Documents/sdcard/x" is <game folder>/x. */
const char *port_path_fixup(const char *real, char *out, size_t cap) {
  const char *p = strstr(real, "Documents/sdcard/");
  if (!p)
    return real;
  char tmp[768];
  snprintf(tmp, sizeof tmp, "%s/%s", dcr_game_root(), p + strlen("Documents/sdcard/"));
  snprintf(out, cap, "%s", tmp);
  return out;
}

static void check_obb(void) {
  static const char *const names[] = {"main.12030." PKG ".obb", "patch.12221." PKG ".obb"};
  for (int i = 0; i < 2; i++) {
    char path[512];
    struct stat st;
    snprintf(path, sizeof path, "%s/gameloft/games/gangstar/%s", dcr_game_root(), names[i]);
    if (stat(path, &st))
      fatal_error("OBB not found:\n%s", path);
    debugPrintf("[rio] OBB %s: %lld bytes\n", names[i], (long long)st.st_size);
  }
}

/* glf::Console::PrintRaw: the engine's own messages, into debug.log */
static void engine_print(const char *t) {
  static int n;
  if (t && n < 3000) {
    n++;
    debugPrintf("[glf] %s\n", t);
  }
}

static void hook_console(void) {
  uint32_t *p = fn("_ZN3glf7Console8PrintRawEPKc");
  if (!gw_engine_write_word(p, 0xe51ff004u) ||
      !gw_engine_write_word(p + 1, (uint32_t)(uintptr_t)engine_print))
    debugPrintf("[rio] console hook failed\n");
}

/* glitch::task::ITask::wait(timeout), from the 1.2.2b code with one change:
 * with no timeout it waits until the task's done flag is set. The original
 * trusts a single condition wait, so an early wake-up lets the caller destroy a
 * task that is still queued. */
static int safe_wait(uint8_t *task, unsigned timeout) {
  void (*lock)(void *) = (void *)(g_base + 0x370cc0);
  void (*unlock)(void *) = (void *)(g_base + 0x370ab0);
  int (*cond)(void *, unsigned) = (void *)(g_base + 0x81d79c);
  volatile uint8_t *done = task + 0x2d;
  int result = 0;
  lock(task + 0x1c);
  if (!*done) {
    result = cond(task + 0x24, timeout);
    if (!timeout) {
      static int logged;
      while (!*done) {
        if (logged < 20) {
          logged++;
          debugPrintf("[rio] task %p: early wake-up, waiting again\n", task);
        }
        unlock(task + 0x1c);
        svcSleepThread(100000ll);
        lock(task + 0x1c);
        if (!*done)
          result = cond(task + 0x24, 0);
      }
    }
  }
  unlock(task + 0x1c);
  return result;
}

static void fix_task_wait(void) {
  uint32_t *p = fn("_ZN6glitch4task5ITask4waitEj");
  if (!gw_engine_write_word(p, 0xe51ff004u) ||
      !gw_engine_write_word(p + 1, (uint32_t)(uintptr_t)safe_wait))
    fatal_error("Could not patch ITask::wait.");
  debugPrintf("[rio] task wait fixed\n");
}

void rio_run(void) {
  jni_init();
  mkdir("gameloft/games/gangstar/data", 0777);
  mkdir("gameloft/games/gangstar/saves", 0777);
  mkdir("gameloft/games/gangstar/temp", 0777);

  int (*onload)(void *, void *) = fn("JNI_OnLoad");
  debugPrintf("[rio] JNI_OnLoad -> 0x%x\n", onload(g_jni_vm, NULL));
  void (*os_onload)(void *) = fn("AndroidOS_JNIOnload");
  os_onload(g_jni_vm);

  void *dpy, *surf;
  gl_up(&dpy, &surf);

  void *cls = jni_class("com/gameloft/android/ANMP/GloftG4HM/GL2JNILib")->obj;
  void (*init)(void *, void *) = fn(SYM "init");
  void (*view)(void *, void *) = fn(SYM "getViewSettings");
  void (*initgl)(void *, void *) = fn(SYM "initGL");
  void (*resize)(void *, void *, int, int) = fn(SYM "resize");
  void (*step)(void *, void *) = fn(SYM "step");
#define INST "Java_com_gameloft_android_ANMP_GloftG4HM_installer_GameInstaller_"
  void *icls = jni_class("com/gameloft/android/ANMP/GloftG4HM/installer/GameInstaller")->obj;
  const char *const steps[] = {INST "initNative", INST "getPublicKey"};
  for (int i = 0; i < 2; i++) {
    void (*f)(void *, void *) = fn(steps[i]);
    f(g_jni_env, icls);
  }
  int **latch = fn("lockPointer3");
  if (!*latch) {
    *latch = malloc(sizeof(int));
    **latch = 1;
  }
  void (*start)(void *, void *) = fn(INST "nativeStart");
  start(g_jni_env, icls);
  if (!*(void **)fn("lockPointer4"))
    fatal_error("nativeStart did not finish.");
  check_obb();
  guard_tasks();
  fix_task_wait();
  hook_console();
  debugPrintf("[rio] init\n");
  init(g_jni_env, cls);
  debugPrintf("[rio] getViewSettings\n");
  view(g_jni_env, cls);
  debugPrintf("[rio] initGL\n");
  initgl(g_jni_env, cls);
  void (*extra)(void *, void *, int) = fn(SYM "setNumExtraContext");
  extra(g_jni_env, cls, 0);
  void (*state)(void *, void *, int) = fn(SYM "stateChanged");
  state(g_jni_env, cls, 1);
  debugPrintf("[rio] resize\n");
  resize(g_jni_env, cls, 1280, 720);

  pad_init();
  unsigned long frame = 0;
  u64 fps_tick = armGetSystemTick();
  unsigned long fps_frame = 0;
  while (!rt_exit_requested() && appletMainLoop()) {
    rt_applet_poll();
    if (!rt_focused()) {
      svcSleepThread(50000000ll);
      continue;
    }
    pad_poll(cls);
    step(g_jni_env, cls);
    preload_world_textures();
    cursor_draw();
    b_eglSwapBuffers(dpy, surf);
    ++frame;
    if (frame <= 10 || frame % 300 == 0)
      debugPrintf("[rio] frame %lu\n", frame);
    const u64 now = armGetSystemTick();
    const u64 elapsed = armTicksToNs(now - fps_tick);
    if (elapsed >= 2000000000ull) {
      const float fps = (float)(frame - fps_frame) * 1e9f / (float)elapsed;
      debugPrintf("[fps] %.1f (frames %lu-%lu, %.2f ms/frame)\n", (double)fps, fps_frame + 1, frame,
                  fps > 0.0f ? 1000.0 / (double)fps : 0.0);
      fps_tick = now;
      fps_frame = frame;
    }
  }
}
