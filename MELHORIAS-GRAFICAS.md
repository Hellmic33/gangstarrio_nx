# Melhorias gráficas — Gangstar Rio NX

Guia do build com melhorias gráficas (filtragem anisotrópica) mantendo os 60 fps.

## O que foi diagnosticado

Analisando o código do port e o `debug.log` do seu console:

- **Resolução interna já é a máxima**: o `rio_game.c` renderiza o jogo em
  **1280x720 fixo** (o limite que o engine da Gameloft suporta, `GW_MAX_W/H`),
  escalado pelo Switch para 1080p no dock. Não há ganho subindo mais.
- **O driver suporta filtragem anisotrópica e o jogo não usa**: o `debug.log`
  mostra `OpenGL ES 3.2 Mesa 20.1` com a extensão
  `GL_EXT_texture_filter_anisotropic`. O engine (Irrlicht, código de 2012)
  nunca pede anisotropia, então ruas, paredes e chão ficam **borrados em
  ângulo** — o defeito visual mais visível do jogo no Switch.
- **Seu build atual não tem FFmpeg**: nenhuma linha `[video]` no log, ou seja,
  a intro do jogo é pulada em silêncio. O novo build inclui o ffmpeg32
  (release oficial do aks796), então a intro volta a tocar (dá para desligar
  em `config.ini` → `[game] movies = false`).

## O que mudou no código

| Arquivo | Mudança |
|---|---|
| `source/gw_gl.c` | **Filtragem anisotrópica**: todo texture uploadado (ATC/S3TC/PVRTC decodificados ou RGBA direto) recebe o fator de `[graphics] anisotropic`. O parâmetro vive no objeto da texture, então 1 chamada por upload — custo zero por frame. |
| `source/dcr_config.c` / `.h` | Nova opção `[graphics] anisotropic = off, 2x, 4x, 8x, 16x, auto` (padrão **4x**). O runtime acrescenta a opção sozinho no seu `config.ini` existente. |
| `.github/workflows/build-graphics.yml` | Workflow que compila o `.nro` pronto (wrapper 32-bit + launcher + FFmpeg). |

**Por que 4x é seguro para os 60 fps:** anisotropia 4x custa alguns ciclos de
textura por pixel no GPU (Tegra X1 faz isso de sobra — o jogo é de 2012 e nem
preenche a tela toda). Se em algum cenário você notar queda, baixe para 2x ou
desligue no `config.ini` — sem recompilar.

**MSAA (anti-aliasing de geometria) foi deliberadamente deixado de fora:** o
contexto EGL é criado pelo port sem `EGL_SAMPLES` e o Mesa 20.1 desse driver
não garante suporte; tentar é risco de tela branca para um ganho menor que o
da anisotropia neste jogo.

## Como compilar (GitHub Actions, sem instalar nada)

1. Entre no GitHub e faça **fork** de `Hellmic33/gangstarrio_nx`
   (botão *Fork*, canto superior direito).
2. No seu fork, envie os **5 arquivos** deste build (arraste para a página do
   repositório → *Add file* → *Upload files*, um por vez, na pasta certa):
   - `source/gw_gl.c` (substitui o existente)
   - `source/dcr_config.c` (substitui o existente)
   - `source/dcr_config.h` (substitui o existente)
   - `source/rio_game.c` (corrige ZL/ZR do zoom e o modo cursor)
   - `.github/workflows/build-graphics.yml` (pasta nova — o upload cria)
   Em cada upload, confirme com *Commit changes*.
3. Opcionalmente, abra **Code → Codespaces → Create codespace on main** para
   editar esses arquivos no navegador. Codespaces não substitui o fork: ele
   abre um computador Linux temporário ligado ao seu repositório. Depois de
   editar, use o terminal:
   ```
   git add source .github
   git commit -m "melhorias graficas e controles"
   git push
   ```
   Em seguida, aba **Actions** → se aparecer aviso, clique *I understand* (workflows de
   fork ficam inativos até ativar). Entre em **Build Gangstar Rio NX
   (graphics)** → botão **Run workflow** → **Run workflow**.
4. Espere ~10-20 min. Quando ficar verde, abra o run e baixe o artifact
   **gangstarrio_nx-graphics** (é um .zip).

## Correção do zoom da minimapa

O tutorial diz:

- **X**: definir a localização do alvo;
- **ZR**: aproximar o zoom;
- **ZL**: afastar o zoom.

O port antigo consumia ZL para alternar o modo cursor/jogo e só enviava os
botões L/R, por isso o zoom não funcionava. Agora:

- **ZL** envia Android `L2` (104);
- **ZR** envia Android `R2` (105);
- **X** continua enviando Android `BUTTON_X` (99);
- clique no analógico esquerdo alterna cursor/jogo.

## Mapeamento completo do controle Switch

| Switch | Menu/cursor | Gameplay |
|---|---|---|
| Analógico esquerdo | Move cursor | Move / dirige |
| Analógico direito | — | Câmera |
| Clique no analógico esquerdo | Alterna modo | Alterna modo |
| A | Tocar/confirmar | Ação |
| B | Voltar/cancelar | Freio ao dirigir |
| X | Botão especial | Define alvo |
| Y | Botão especial | Botão especial |
| L / R | Ombros Android L1/R1 | Ombros Android L1/R1 |
| ZL / ZR | — | Zoom afastar/aproximar |
| D-pad | Navegação Android | Navegação Android |
| + | Pausa | Pausa |
| − | — | Próxima rádio |

O HOME e o botão de captura continuam sendo controlados pelo sistema do
Switch. O clique no analógico direito não foi inventado para nenhuma função,
porque o jogo Android não possui uma ação correspondente confirmada.

Isso elimina o conflito. No jogo, clique o analógico esquerdo uma vez para
entrar no modo de jogo e use ZL/ZR para testar o zoom.

## Como instalar no Switch

1. Extraia o artifact. O arquivo que vai para o console é
   `launcher/gangstarrio_nx.nro`.
2. No cartão SD (via leitor ou FTP/Data Explorer), substitua
   `switch/gangstarrio_nx/gangstarrio_nx.nro` pelo novo.
   **Não precisa refazer o forwarder** do Sphaira — o launcher se
   auto-atualiza quando o número de build é maior.
3. Abra o jogo normally. Na primeira vez, o `config.ini` ganha a linha
   `anisotropic = 4x` sozinho.

## Como conferir que funcionou

No `switch/gangstarrio_nx/debug.log`, depois de iniciar:

```
[gl] anisotropic filtering: 4x (driver max 16x)
[video] intro.mp4: 854x480 ...        <- a intro agora decompila
```

Visualmente: as estradas e o chão vistos de trás do carro / da câmera alta
devem ficar **nítidos até o horizonte**, em vez de escorregando/borrados.

## Ajustes (config.ini, sem recompilar)

| Opção | Valores | Efeito |
|---|---|---|
| `[graphics] anisotropic` | `off` / `2x` / `4x` / `8x` / `16x` / `auto` | 4x é o equilíbrio; `auto` = máximo do driver (16x no X1). Se notar queda de fps, desça. |
| `[display] resolution` | `720` / `1080` / `auto` | já está em `auto` (1080p no dock). |
| `[game] movies` | `true` / `false` | a intro volta a tocar neste build; desligue se preferir pular. |

## Se o workflow falhar

- Abra o run vermelho → etapa falha → copie o log e mande para eu ver.
- Causa provável se falhar só o passo do FFmpeg: a release do ffmpeg32 pode
  não bater com o `gw_video.c`. Solução: apague o passo *portlibs32 (ffmpeg32)*
  do workflow — o build sai igual ao atual (sem intro), mas com anisotropia.
