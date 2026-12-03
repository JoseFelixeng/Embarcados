# Embarcados

Projeto de **Tetris no ESP32S** utilizando uma **matriz de LED 32x8 (4 módulos MAX7219 FC16)** na orientação vertical (8x32) e um **joystick analógico com botão**.

### Imagens do Game

![imagem do projeto](/imagens/image.png)

## Estrutura dos Arquivos

- [matrix_led/matrix_led.ino](matrix_led/matrix_led.ino) — Teste isolado da matriz de LED 32x8 (`MD_Parola` / `MD_MAX72xx`).
- [joystick/joystick.ino](joystick/joystick.ino) — Teste isolado do joystick analógico no ESP32.
- [tetris/](tetris/) — Projeto modular do Tetris para abrir diretamente na **Arduino IDE**:
  - [tetris/tetris.ino](tetris/tetris.ino) — Ponto de entrada (`setup`/`loop`) que integra entrada, lógica e tela.
  - [tetris/Config.h](tetris/Config.h) — Pinos, calibração do joystick, orientação da matriz e tempos do jogo.
  - [tetris/Tetrominoes.h](tetris/Tetrominoes.h) — Formas e rotações das 7 peças clássicas (`I, O, T, S, Z, J, L`).
  - [tetris/TetrisGame.h](tetris/TetrisGame.h) / [tetris/TetrisGame.cpp](tetris/TetrisGame.cpp) — Motor puro do jogo (tabuleiro 8x32, sorteio 7-bag, colisões, wall-kick, pontuação, níveis e Game Over).
  - [tetris/Input.h](tetris/Input.h) / [tetris/Input.cpp](tetris/Input.cpp) — Leitura do joystick com zona morta, repetição lateral (DAS/ARR) e debounce do botão `SW`.
  - [tetris/Display.h](tetris/Display.h) / [tetris/Display.cpp](tetris/Display.cpp) — Renderização na matriz 8x32 via `MD_MAX72XX`, ícone de pausa e placar rolante no Game Over.

## Ligações no ESP32S

### Matriz de LED 32x8 (MAX7219 FC16)
- `DIN` → `GPIO 23` (SPI MOSI)
- `CLK` → `GPIO 18` (SPI SCK)
- `CS`  → `GPIO 5`
- `VCC` / `GND` → alimentação adequada (5V/3.3V conforme módulo)

### Joystick (KY-023)
- `VRx` → `GPIO 34`
- `VRy` → `GPIO 35`
- `SW`  → `GPIO 25` (`INPUT_PULLUP`)
- `+5V` / `GND` → `3.3V` (recomendado para ADC do ESP32) e `GND`

## Controles

- **Esquerda / Direita**: move a peça lateralmente (segurar repete automaticamente).
- **Baixo**: acelera a queda (*soft drop*).
- **Cima** ou **toque no botão `SW`**: rotaciona a peça.
- **Segurar botão `SW` (~0,7 s)**: pausa / retoma o jogo.
- **Botão `SW` no Game Over**: reinicia a partida.

## Como Replicar e Ajustar Orientação

1. Instale a biblioteca **`MD_MAX72XX`** (por MajicDesigns) no Gerenciador de Bibliotecas da Arduino IDE.
2. Abra [tetris/tetris.ino](tetris/tetris.ino) na Arduino IDE (os módulos `.h`/`.cpp` da pasta `tetris/` serão carregados automaticamente como abas).
3. Se a imagem ficar de ponta-cabeça ou espelhada na sua montagem vertical, ajuste em [tetris/Config.h](tetris/Config.h):
   - `DISPLAY_TOP_AT_MODULE_0` (`true` / `false`)
   - `DISPLAY_FLIP_X` (`true` / `false`)
4. Se os eixos do joystick estiverem trocados ou invertidos na sua caixa/protoboard, ajuste em [tetris/Config.h](tetris/Config.h):
   - `JOY_SWAP_XY`, `JOY_INVERT_X`, `JOY_INVERT_Y`


## Som no Game
Utilizando um buzzer para gerar os efeitos sonoros e os arquivos `Audio.h` e `Audio.cpp` foi adicionado ao jogo a dinâmica de som. 
1. Instalar a Biblioteca `Audio`.
2. Gerar os prefixos para a pinagem do buzzer. 
3. Adicionar um vetor com as notas do tema tetris.
4. Criar as funções para o loop de audio e eventos.