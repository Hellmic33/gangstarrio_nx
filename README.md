# Gangstar Rio NX

Unofficial so-loader port of the Android version 1.2.2b of **Gangstar Rio: City of Saints** for Nintendo Switch (Atmosphère).

Fan project, not affiliated with Gameloft or Nintendo. **The game is not included.** Use your own APK and OBB files.

**Downloads:** [GitHub Releases](https://github.com/Hellmic33/gangstarrio_nx/releases)

**[English](#english)** | **[Português](#português)**

---

## English

### Status

Experimental but playable. Menus, gameplay, sound and controller input have been tested on hardware. A touch screen is not required.

The port targets 60 FPS, and lighter scenes reach it, but **60 FPS is not guaranteed in every area**. Heavy scenes can drop to around 30 FPS or below, especially at `1280x720`. Lowering `render_size` improves performance.

### What's new in v0.2.0

- Complete Nintendo Switch control mapping:
  - **ZL / ZR**: zoom out / zoom in;
  - **B**: back/cancel in menus and brake while driving;
  - left-stick click: switch between cursor mode and game mode;
  - **+**: pause; **−**: next radio station while driving.
- Configurable audio volume from **0% to 200%**, with a limiter to prevent clipping.
- Audio gain applied to the OpenSL ES path used by the game.
- Configurable anisotropic texture filtering (`off`, `2x`, `4x`, `8x`, `16x`, `auto`). Default: `4x`.
- Engine texture preload after the map loads, reducing textures and buildings appearing late.
- FPS reported to `debug.log` every two seconds.
- Selectable internal render size: `800x480`, `854x480`, `1024x600` or `1280x720`.
- Optional touch-screen input and CPU boost during startup.
- Build scripts and GitHub Actions workflow for the launcher `.nro`.

### Requirements

- Nintendo Switch with **Atmosphère** and **Homebrew Menu** (hbmenu).
- Your own **Gangstar Rio: City of Saints 1.2.2b** Android APK (armeabi-v7a).
- The matching OBB files from your own copy of the game:
  - `main.12030.com.gameloft.android.ANMP.GloftG4HM.obb`
  - `patch.12221.com.gameloft.android.ANMP.GloftG4HM.obb`
- SD card with enough space for the game, cache and saves.
- Optional: the latest **Sphaira** version if you want a HOME Menu forwarder.

### Installation

1. Download `gangstarrio_nx.nro` from the latest release, or extract it from `gangstarrio_nx-v0.2.0.zip`.
2. Copy it to:

   ```text
   /switch/gangstarrio_nx/gangstarrio_nx.nro
   ```

3. Copy your original APK (armeabi-v7a) to `/switch/gangstarrio_nx/`. The launcher detects the APK in this folder.
4. Copy the two OBB files to:

   ```text
   /switch/gangstarrio_nx/gameloft/games/gangstar/
   ```

   with their original names:

   ```text
   main.12030.com.gameloft.android.ANMP.GloftG4HM.obb
   patch.12221.com.gameloft.android.ANMP.GloftG4HM.obb
   ```

5. Keep your existing saves, OBBs and `config.ini` when updating the `.nro`.

Expected layout:

```text
SD Card/
└── switch/
    └── gangstarrio_nx/
        ├── gangstarrio_nx.nro
        ├── config.ini
        ├── debug.log
        ├── <your original>.apk
        └── gameloft/
            └── games/
                └── gangstar/
                    ├── main.12030.com.gameloft.android.ANMP.GloftG4HM.obb
                    ├── patch.12221.com.gameloft.android.ANMP.GloftG4HM.obb
                    ├── data/
                    ├── saves/
                    └── temp/
```

The `.nro` is the launcher and carries the 32-bit game payload; the release file is about **4 MB**. If it is only around 200 KB, it is an incomplete/stale build and the game will not launch correctly.

### Launching

1. Start **Homebrew Menu** and select `gangstarrio_nx.nro`.
2. The first launch may take a while while the APK is unpacked and caches are prepared. Do not power off during this step.
3. A HOME Menu forwarder is optional. In **Sphaira**, use:

   ```text
   Homebrew > Gangstar Rio: City of Saints > Install Forwarder
   ```

If Sphaira cannot analyze the `.nro` or the forwarder fails, launch `gangstarrio_nx.nro` directly from Homebrew Menu and update Sphaira. An old forwarder may need to be removed and recreated.

### Controls

Click the **left stick** to switch between cursor mode (menus) and game mode.

| Button | Cursor mode | Game mode |
|---|---|---|
| Left stick | Move cursor | Move / steer |
| Right stick | | Camera |
| D-pad | Directional input | Directional input |
| A | Tap / confirm | Action |
| B | Back / cancel | Brake while driving |
| X | | Target / Android X action |
| Y | | Android Y action |
| L / R | Shoulder actions | Shoulder actions |
| ZL | | Zoom out |
| ZR | | Zoom in |
| Left-stick click | Switch to game mode | Switch to cursor mode |
| + | Pause | Pause |
| − | | Next radio station while driving |

Touch input also works in handheld mode when `touch_screen = true`.

### Configuration

`config.ini` is created next to the `.nro` on first launch:

```text
/switch/gangstarrio_nx/config.ini
```

The file is read once at startup; changes apply the next time the game starts. Delete it to restore the defaults.

| Section | Option | Default | Description |
|---|---|---|---|
| `[game]` | `language` | `en` | Game language: `en`, `fr`, `de`, `es`, `it`, `ja` |
| `[game]` | `movies` | `true` | Play the intro movie. Any button skips it |
| `[game]` | `frame_ms` | `0` | Minimum frame time in ms. `0` = up to 60 FPS; `50` = 20 FPS |
| `[sound]` | `volume` | `100` | Master volume from `0` to `200` percent |
| `[graphics]` | `render_size` | `800x480` | Internal render size: `800x480`, `854x480`, `1024x600`, `1280x720` |
| `[graphics]` | `anisotropic` | `4x` | Texture filtering: `off`, `2x`, `4x`, `8x`, `16x`, `auto` |
| `[graphics]` | `preload_textures` | `true` | Preload world textures after the map loads |
| `[controls]` | `touch_screen` | `true` | Enable direct touch input in handheld mode |
| `[debug]` | `log_input` | `false` | Log touches and keys to `debug.log` |
| `[debug]` | `log_sound` | `false` | Log sound loading/playback to `debug.log` |
| `[debug]` | `log_file_access` | `false` | Log file accesses to `debug.log` |
| `[debug]` | `gl_trace` | `false` | Check OpenGL calls and log errors |

Example quality-focused configuration:

```ini
[sound]
volume = 200

[graphics]
render_size = 1280x720
anisotropic = 4x
preload_textures = true
```

- `volume = 100` keeps the original level. `200` applies twice the internal gain. A limiter reduces clipping when several sounds play together. The console volume still applies.
- `preload_textures = true` uses the game's own `PreloadTextures` routine. It makes the first load longer but reduces textures and buildings appearing late during gameplay. It does not remove every streaming pop-in.
- `1280x720` is the sharpest internal size but the heaviest. Use `1024x600` or `800x480` if performance is more important than sharpness.
- `anisotropic = 4x` is the recommended balance; `auto` uses the driver maximum.

### Performance, loading and FPS

- Startup frames can take several seconds. The first launch is slower because the APK is unpacked and the cache is built.
- CPU boost is enabled by default while the game starts. It ends automatically after the first picture.
- `preload_textures = true` can significantly extend loading after the map opens. Disable it if you prefer a faster initial load.
- Observed performance at `1280x720` reaches 60 FPS in lighter scenes, but heavy scenes can fall to around 30 FPS or below. This is GPU workload, not an intentional 30 FPS cap.
- Lowering `render_size` to `1024x600` or `800x480` is the most effective way to improve frame rate.

The port writes FPS information to `/switch/gangstarrio_nx/debug.log` every two seconds:

```text
[fps] 60.0 (frames 244-363, 16.67 ms/frame)
```

Useful lines to check in `debug.log`:

```text
[gl] anisotropic filtering: 4x (driver max 16x)
[audio] Rio master gain: 200% (OpenSL limiter on)
[rio] preloading world textures
[rio] world texture preload complete
[fps] ...
```

### Troubleshooting

- **Sphaira says it cannot analyze the NRO or the forwarder fails:** confirm the path is `/switch/gangstarrio_nx/gangstarrio_nx.nro`, confirm the file is about 4 MB, update Sphaira, or launch directly from Homebrew Menu.
- **Old forwarder icon gives an error:** the launcher can repair an icon previously overwritten by an older launcher. Remove the old forwarder and either launch the `.nro` from Homebrew Menu or create a new forwarder with the latest Sphaira.
- **Long black screen or long loads:** expected on first launch and while textures are preloaded. Wait for the game to finish.
- **Pop-in during gameplay:** keep `preload_textures = true`; the game still streams distant geometry. Reducing render size can also help.
- **Low FPS:** lower `render_size` to `1024x600` or `800x480`, keep `anisotropic = 4x`, and test with `preload_textures = false` only to compare loading behavior.
- **Missing APK or OBB error:** check that the APK is directly in `/switch/gangstarrio_nx/` and that both OBB files have their full original names inside `/switch/gangstarrio_nx/gameloft/games/gangstar/`.
- **No sound or clipping:** set `[sound] volume = 100` to compare with the original level. The intended maximum is `200`.
- **Missing Flash methods in the log** (`gotoAndStop`, `onPress`, `onRelease`): these warnings come from the game's Flash menu layer and are non-fatal.

### Build from source

Builds require Linux with Docker (for example GitHub Codespaces), Git, and the AArch32 toolchain. The scripts call the runtime's devkitPro/Docker build.

```bash
git clone --recursive https://github.com/Hellmic33/gangstarrio_nx.git
cd gangstarrio_nx

# Patched libnx32 next to this folder. If using another location,
# export DCR_LIBNX32=/path/to/libnx32/prefix
git clone https://github.com/aks796/libnx32.git ../libnx32
(cd ../libnx32 && ./build.sh)

# Mesa32 renderer (downloads the release into portlibs32/)
tools/get_portlibs.sh

# Optional: FFmpeg32 for the intro movie
git clone https://github.com/aks796/ffmpeg32.git ../ffmpeg32
(cd ../ffmpeg32 && ./build.sh)
cp -R ../ffmpeg32/prefix/lib/. portlibs32/lib/
cp -R ../ffmpeg32/prefix/include/. portlibs32/include/

# Build the 32-bit wrapper (NSP) and then the 64-bit launcher (NRO)
bash build.sh
bash launcher/build.sh
```

Outputs:

```text
gangstarrio_nx.nsp
gangstarrio_nx.build
launcher/gangstarrio_nx.nro   # approximately 4 MB
```

If a previous launcher build failed after creating a partial `.nro`, force a clean repack:

```bash
rm -rf launcher/build launcher/romfs launcher/gangstarrio_nx.nro
bash launcher/build.sh
```

The same build can be run manually from the **Actions** tab on GitHub using the workflow **Build Gangstar Rio NX (graphics)** (`workflow_dispatch`).

### Credits

- **Hellmic33**: Gangstar Rio port and Switch testing
- **Iqbalriz**: [gangstarwch_nx](https://github.com/iqbalriz/gangstarwch_nx), the base of this port (MIT)
- **aks796**: [android32](https://github.com/aks796/android32), mesa32 and libnx32
- **brenu**: [gangstar-rio-vita](https://github.com/brenu/gangstar-rio-vita), reference for startup, camera, brake and tasks (GPL-3.0)
- **MetalSyntax**: [Gangstar-Rio-vita](https://github.com/MetalSyntax/Gangstar-Rio-vita), JNI and startup reference (MIT)
- **Andy Nguyen, Rinnegatamante, Volodymyr Atamanenko**: so-loader groundwork
- Code written with the help of Claude (Anthropic)

### License

GPL-3.0 (see `LICENSE`). The MIT notices of the source projects still apply.

---

## Português

### Estado

Experimental, mas jogável. Menu, gameplay, som e controles foram testados em hardware real. A tela de toque não é obrigatória.

O port busca 60 FPS e alcança isso em cenas mais leves, mas **não garante 60 FPS em todas as áreas**. Cenas pesadas podem cair para cerca de 30 FPS ou menos, principalmente em `1280x720`. Reduzir `render_size` melhora o desempenho.

### Novidades da v0.2.0

- Mapeamento completo para controle Nintendo Switch:
  - **ZL / ZR**: afastar / aproximar o zoom;
  - **B**: voltar/cancelar nos menus e frear ao dirigir;
  - clique no analógico esquerdo: alterna entre modo cursor e modo jogo;
  - **+**: pausa; **−**: próxima estação de rádio ao dirigir.
- Volume configurável de **0% a 200%**, com limiter para evitar clipping.
- Ganho de áudio aplicado ao caminho OpenSL ES usado pelo jogo.
- Filtragem anisotrópica configurável (`off`, `2x`, `4x`, `8x`, `16x`, `auto`). Padrão: `4x`.
- Pró-carga de texturas do próprio engine depois que o mapa carrega, reduzindo texturas e prédios aparecendo tarde.
- FPS registrado no `debug.log` a cada dois segundos.
- Resolução interna selecionável: `800x480`, `854x480`, `1024x600` ou `1280x720`.
- Tela de toque opcional e CPU boost durante a inicialização.
- Scripts de build e workflow do GitHub Actions para gerar o `.nro`.

### Requisitos

- Nintendo Switch com **Atmosphère** e **Homebrew Menu** (hbmenu).
- Seu próprio APK Android do **Gangstar Rio: City of Saints 1.2.2b** (armeabi-v7a).
- Os OBBs correspondentes da sua própria cópia do jogo:
  - `main.12030.com.gameloft.android.ANMP.GloftG4HM.obb`
  - `patch.12221.com.gameloft.android.ANMP.GloftG4HM.obb`
- Cartão SD com espaço para o jogo, cache e saves.
- Opcional: **Sphaira** atualizado, caso queira criar um forwarder no Menu HOME.

### Instalação

1. Baixe `gangstarrio_nx.nro` da Release mais recente ou extraia de `gangstarrio_nx-v0.2.0.zip`.
2. Copie para:

   ```text
   /switch/gangstarrio_nx/gangstarrio_nx.nro
   ```

3. Copie seu APK original (armeabi-v7a) para `/switch/gangstarrio_nx/`. O launcher detecta o APK nessa pasta.
4. Copie os dois OBBs para:

   ```text
   /switch/gangstarrio_nx/gameloft/games/gangstar/
   ```

   mantendo os nomes originais:

   ```text
   main.12030.com.gameloft.android.ANMP.GloftG4HM.obb
   patch.12221.com.gameloft.android.ANMP.GloftG4HM.obb
   ```

5. Ao atualizar o `.nro`, mantenha seus saves, OBBs e `config.ini`.

Estrutura esperada:

```text
SD Card/
└── switch/
    └── gangstarrio_nx/
        ├── gangstarrio_nx.nro
        ├── config.ini
        ├── debug.log
        ├── <seu APK original>.apk
        └── gameloft/
            └── games/
                └── gangstar/
                    ├── main.12030.com.gameloft.android.ANMP.GloftG4HM.obb
                    ├── patch.12221.com.gameloft.android.ANMP.GloftG4HM.obb
                    ├── data/
                    ├── saves/
                    └── temp/
```

O `.nro` é o launcher e carrega internamente o payload 32-bit do jogo; o arquivo da Release tem cerca de **4 MB**. Se tiver apenas cerca de 200 KB, é um build incompleto/antigo e o jogo não iniciará corretamente.

### Como iniciar

1. Abra o **Homebrew Menu** e selecione `gangstarrio_nx.nro`.
2. A primeira execução pode demorar enquanto o APK é descompactado e os caches são preparados. Não desligue o console nessa etapa.
3. O forwarder no Menu HOME é opcional. No **Sphaira**, use:

   ```text
   Homebrew > Gangstar Rio: City of Saints > Install Forwarder
   ```

Se o Sphaira não conseguir analisar o `.nro` ou o forwarder falhar, abra `gangstarrio_nx.nro` diretamente pelo Homebrew Menu e atualize o Sphaira. Um forwarder antigo pode precisar ser removido e criado novamente.

### Controles

Clique no **analógico esquerdo** para alternar entre o modo cursor (menus) e o modo jogo.

| Botão | Modo cursor | Modo jogo |
|---|---|---|
| Analógico esquerdo | Move o cursor | Move / dirige |
| Analógico direito | | Câmera |
| D-pad | Entrada direcional | Entrada direcional |
| A | Toca / confirma | Ação |
| B | Voltar / cancelar | Freio ao dirigir |
| X | | Alvo / ação X do Android |
| Y | | Ação Y do Android |
| L / R | Ações de ombro | Ações de ombro |
| ZL | | Afastar zoom |
| ZR | | Aproximar zoom |
| Clique no analógico esquerdo | Volta ao modo jogo | Volta ao modo cursor |
| + | Pausa | Pausa |
| − | | Próxima estação de rádio ao dirigir |

A tela de toque também funciona no modo portátil quando `touch_screen = true`.

### Configuração

O `config.ini` é criado ao lado do `.nro` na primeira execução:

```text
/switch/gangstarrio_nx/config.ini
```

O arquivo é lido uma vez na inicialização; alterações valem a partir do próximo início do jogo. Apague o arquivo para voltar aos padrões.

| Seção | Opção | Padrão | Descrição |
|---|---|---|---|
| `[game]` | `language` | `en` | Idioma: `en`, `fr`, `de`, `es`, `it`, `ja` |
| `[game]` | `movies` | `true` | Tocar o filme de abertura. Qualquer botão pula |
| `[game]` | `frame_ms` | `0` | Tempo mínimo por frame em ms. `0` = até 60 FPS; `50` = 20 FPS |
| `[sound]` | `volume` | `100` | Volume geral de `0` a `200` por cento |
| `[graphics]` | `render_size` | `800x480` | Resolução interna: `800x480`, `854x480`, `1024x600`, `1280x720` |
| `[graphics]` | `anisotropic` | `4x` | Filtragem de texturas: `off`, `2x`, `4x`, `8x`, `16x`, `auto` |
| `[graphics]` | `preload_textures` | `true` | Pré-carregar texturas do mundo após carregar o mapa |
| `[controls]` | `touch_screen` | `true` | Ativar toque direto no modo portátil |
| `[debug]` | `log_input` | `false` | Registrar toques e botões no `debug.log` |
| `[debug]` | `log_sound` | `false` | Registrar sons carregados/tocados no `debug.log` |
| `[debug]` | `log_file_access` | `false` | Registrar acessos a arquivos no `debug.log` |
| `[debug]` | `gl_trace` | `false` | Verificar chamadas OpenGL e registrar erros |

Exemplo de configuração voltada à qualidade:

```ini
[sound]
volume = 200

[graphics]
render_size = 1280x720
anisotropic = 4x
preload_textures = true
```

- `volume = 100` mantém o nível original. `200` aplica o dobro do ganho interno. O limiter reduz clipping quando vários sons tocam juntos. O volume do console continua valendo.
- `preload_textures = true` usa a rotina `PreloadTextures` do próprio jogo. O primeiro carregamento fica mais longo, mas reduz texturas e prédios aparecendo tarde durante o gameplay. Isso não elimina todo o streaming.
- `1280x720` é a resolução interna mais nítida e também a mais pesada. Use `1024x600` ou `800x480` se desempenho for mais importante que nitidez.
- `anisotropic = 4x` é o equilíbrio recomendado; `auto` usa o máximo do driver.

### Desempenho, carregamento e FPS

- Os primeiros frames podem levar vários segundos. A primeira execução é mais lenta porque o APK é descompactado e o cache é criado.
- O CPU boost vem ativado por padrão durante a inicialização e termina após a primeira imagem do jogo.
- `preload_textures = true` pode aumentar bastante o carregamento após o mapa abrir. Desative se preferir carregar mais rápido.
- Em `1280x720`, o jogo alcança 60 FPS em cenas leves, mas cenas pesadas podem cair para cerca de 30 FPS ou menos. Isso é carga de GPU, não um limite artificial de 30 FPS.
- Reduzir `render_size` para `1024x600` ou `800x480` é a forma mais eficaz de melhorar a taxa de quadros.

O port grava o FPS em `/switch/gangstarrio_nx/debug.log` a cada dois segundos:

```text
[fps] 60.0 (frames 244-363, 16.67 ms/frame)
```

Linhas úteis para conferir no `debug.log`:

```text
[gl] anisotropic filtering: 4x (driver max 16x)
[audio] Rio master gain: 200% (OpenSL limiter on)
[rio] preloading world textures
[rio] world texture preload complete
[fps] ...
```

### Solução de problemas

- **O Sphaira não analisa o NRO ou o forwarder falha:** confirme o caminho `/switch/gangstarrio_nx/gangstarrio_nx.nro`, confirme que o arquivo tem cerca de 4 MB, atualize o Sphaira ou inicie diretamente pelo Homebrew Menu.
- **Ícone de forwarder antigo dá erro:** o launcher consegue corrigir um ícone que foi sobrescrito por um launcher antigo. Remova o forwarder antigo e abra o `.nro` pelo Homebrew Menu ou crie um novo forwarder com o Sphaira atualizado.
- **Tela preta longa ou carregamento demorado:** é esperado na primeira execução e durante a pró-carga de texturas. Aguarde o jogo terminar.
- **Texturas e prédios aparecendo durante o jogo:** mantenha `preload_textures = true`; o jogo ainda faz streaming de geometria à distância. Reduzir a resolução também pode ajudar.
- **FPS baixo:** reduza `render_size` para `1024x600` ou `800x480`, mantenha `anisotropic = 4x` e teste `preload_textures = false` apenas para comparar o carregamento.
- **Erro de APK ou OBB ausente:** confira se o APK está diretamente em `/switch/gangstarrio_nx/` e se os dois OBBs estão com os nomes originais completos em `/switch/gangstarrio_nx/gameloft/games/gangstar/`.
- **Sem som ou com clipping:** use `[sound] volume = 100` para comparar com o nível original. O máximo pretendido é `200`.
- **Métodos Flash ausentes no log** (`gotoAndStop`, `onPress`, `onRelease`): são avisos da camada de menus Flash do jogo e não são fatais.

### Compilar do código-fonte

O build requer Linux com Docker (por exemplo GitHub Codespaces), Git e a toolchain AArch32. Os scripts usam o build Docker/devkitPro do runtime.

```bash
git clone --recursive https://github.com/Hellmic33/gangstarrio_nx.git
cd gangstarrio_nx

# libnx32 corrigido ao lado desta pasta. Em outro local,
# export DCR_LIBNX32=/caminho/para/libnx32/prefix
git clone https://github.com/aks796/libnx32.git ../libnx32
(cd ../libnx32 && ./build.sh)

# Renderizador Mesa32 (baixa a release para portlibs32/)
tools/get_portlibs.sh

# Opcional: FFmpeg32 para o filme de abertura
git clone https://github.com/aks796/ffmpeg32.git ../ffmpeg32
(cd ../ffmpeg32 && ./build.sh)
cp -R ../ffmpeg32/prefix/lib/. portlibs32/lib/
cp -R ../ffmpeg32/prefix/include/. portlibs32/include/

# Compila o wrapper 32-bit (NSP) e depois o launcher 64-bit (NRO)
bash build.sh
bash launcher/build.sh
```

Arquivos gerados:

```text
gangstarrio_nx.nsp
gangstarrio_nx.build
launcher/gangstarrio_nx.nro   # aproximadamente 4 MB
```

Se um build anterior do launcher falhou depois de criar um `.nro` parcial, force a recriação completa:

```bash
rm -rf launcher/build launcher/romfs launcher/gangstarrio_nx.nro
bash launcher/build.sh
```

O mesmo build pode ser executado manualmente na aba **Actions** do GitHub pelo workflow **Build Gangstar Rio NX (graphics)** (`workflow_dispatch`).

### Créditos

- **Hellmic33**: port de Gangstar Rio e testes no Switch
- **Iqbalriz**: [gangstarwch_nx](https://github.com/iqbalriz/gangstarwch_nx), base deste port (MIT)
- **aks796**: [android32](https://github.com/aks796/android32), mesa32 e libnx32
- **brenu**: [gangstar-rio-vita](https://github.com/brenu/gangstar-rio-vita), referência de inicialização, câmera, freio e missões (GPL-3.0)
- **MetalSyntax**: [Gangstar-Rio-vita](https://github.com/MetalSyntax/Gangstar-Rio-vita), referência de JNI e inicialização (MIT)
- **Andy Nguyen, Rinnegatamante, Volodymyr Atamanenko**: base do so-loader
- Código escrito com ajuda do Claude (Anthropic)

### Licença

GPL-3.0 (veja `LICENSE`). Os avisos MIT dos projetos de origem continuam valendo.
