# gangstarrio_nx

Port não oficial (so-loader) da versão Android 1.2.2b de Gangstar Rio: City of Saints
para Nintendo Switch com Atmosphère. Projeto de fãs, sem vínculo com a Gameloft ou a Nintendo.

**Este repositório não contém nem fornece o jogo.** Use o seu próprio APK e OBBs.

## Estado
Experimental. Menu, gameplay, som e controles funcionaram no console do autor.
A tela de toque não é necessária.

## Compilar (Linux com Docker, por exemplo GitHub Codespaces)
    git clone --recursive <url deste repositório> gangstarrio_nx
    git clone https://github.com/aks796/libnx32.git
    ./libnx32/build.sh
    cd gangstarrio_nx
    tools/get_portlibs.sh && ./build.sh && launcher/build.sh

## Instalar
Em /switch/gangstarrio_nx/ coloque o gangstarrio_nx.nro e o APK 1.2.2b (armeabi-v7a).
Em /switch/gangstarrio_nx/gameloft/games/gangstar/ coloque os OBBs main.12030 e patch.12221.
Crie um forwarder no Sphaira.

## Créditos
- Hellmic33: port para Gangstar Rio e testes no Switch
- Código escrito com ajuda do Claude (Anthropic)
- Iqbalriz: gangstarwch_nx, a base deste port (MIT)
- aks796: android32, mesa32 e libnx32
- brenu: gangstar-rio-vita, referência de inicialização, câmera, freio e tarefas (GPL-3.0)
- MetalSyntax: Gangstar-Rio-vita, referência de JNI e inicialização (MIT)
- Andy Nguyen, Rinnegatamante e Volodymyr Atamanenko: trabalho de base dos so-loaders

## Licença
GPL-3.0 (arquivo LICENSE). Os avisos MIT dos projetos de origem continuam válidos.
