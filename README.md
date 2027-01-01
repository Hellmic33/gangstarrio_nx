# gangstarrio_nx

**[English](#english)** | **[Português](#português)**

## English

Unofficial so-loader port of the Android version 1.2.2b of **Gangstar Rio: City of Saints** for Nintendo Switch (Atmosphère).

Fan project, not affiliated with Gameloft or Nintendo. **The game is not included.** Use your own APK and OBB files.

**Status:** experimental. Menu, gameplay, sound and controller input worked on the author's console. A touch screen is not required.

### Build (Linux with Docker, e.g. GitHub Codespaces)

    git clone --recursive https://github.com/Hellmic33/gangstarrio_nx.git
    git clone https://github.com/aks796/libnx32.git
    ./libnx32/build.sh
    cd gangstarrio_nx
    tools/get_portlibs.sh && ./build.sh && launcher/build.sh

### Install

1. Put `launcher/gangstarrio_nx.nro` and your 1.2.2b APK (armeabi-v7a) in `/switch/gangstarrio_nx/`.
2. Put the `main.12030` and `patch.12221` OBB files in `/switch/gangstarrio_nx/gameloft/games/gangstar/`.
3. Create a forwarder in Sphaira and start the game from it.

### Controls

Left-stick click switches between cursor mode (menus) and game mode.

| Button | Cursor mode | Game mode |
|---|---|---|
| Left stick | Move cursor | Move / steer |
| Right stick | | Camera |
| A | Tap | Action |
| B | Back/cancel | Brake (driving) |
| L stick click | Switch mode | Switch mode |
| L/R | Shoulder actions | Shoulder actions |
| ZL | | Zoom out |
| ZR | | Zoom in |
| − | | Next radio station (driving) |
| + | Pause | Pause |

## Português

Port não oficial (so-loader) da versão Android 1.2.2b de **Gangstar Rio: City of Saints** para Nintendo Switch (Atmosphère).

Projeto de fãs, sem vínculo com a Gameloft ou a Nintendo. **O jogo não está incluído.** Use o seu próprio APK e OBBs.

**Estado:** experimental. Menu, gameplay, som e controles funcionaram no console do autor. A tela de toque não é necessária.

### Compilar e instalar

Use os comandos da seção [Build](#build-linux-with-docker-eg-github-codespaces).

1. Coloque o `gangstarrio_nx.nro` e o seu APK 1.2.2b (armeabi-v7a) em `/switch/gangstarrio_nx/`.
2. Coloque os OBBs `main.12030` e `patch.12221` em `/switch/gangstarrio_nx/gameloft/games/gangstar/`.
3. Crie um forwarder no Sphaira e abra o jogo por ele.

### Controles

O clique no analógico esquerdo alterna entre o modo cursor (menus) e o modo de jogo. O **A** toca ou executa a ação, **B** volta nos menus e freia ao dirigir, **ZL** afasta o zoom, **ZR** aproxima, o **−** troca a rádio e o **+** pausa.

### Áudio

Em `config.ini`, use `[sound] volume = 200` para o dobro do ganho padrão.
O mixer aplica um limiter somente quando necessário para evitar clipping quando
vários sons tocam ao mesmo tempo.

## Credits / Créditos

- **Hellmic33**: Gangstar Rio port and Switch testing
- **Iqbalriz**: [gangstarwch_nx](https://github.com/iqbalriz/gangstarwch_nx), the base of this port (MIT)
- **aks796**: [android32](https://github.com/aks796/android32), mesa32 and libnx32
- **brenu**: [gangstar-rio-vita](https://github.com/brenu/gangstar-rio-vita), reference for startup, camera, brake and tasks (GPL-3.0)
- **MetalSyntax**: [Gangstar-Rio-vita](https://github.com/MetalSyntax/Gangstar-Rio-vita), JNI and startup reference (MIT)
- **Andy Nguyen, Rinnegatamante, Volodymyr Atamanenko**: so-loader groundwork
- Code written with the help of Claude (Anthropic)

## License

GPL-3.0 (see `LICENSE`). The MIT notices of the source projects still apply.
