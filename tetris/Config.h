#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

// =============================================================================
// Configuracao da Matriz de LED 32x8 (MAX7219 / FC16)
// Hardware SPI do ESP32: DIN = GPIO 23, CLK = GPIO 18
// =============================================================================
#define DISPLAY_HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define DISPLAY_MAX_DEVICES   4
#define DISPLAY_CS_PIN        5
#define DISPLAY_INTENSITY     4   // Brilho de 0 a 15

// Dimensoes logicas do campo de Tetris (orientacao vertical 8x32)
constexpr uint8_t BOARD_WIDTH  = 8;
constexpr uint8_t BOARD_HEIGHT = 32;

// Ajuste de orientacao fisica da matriz (mude true/false se estiver invertida)
constexpr bool DISPLAY_TOP_AT_MODULE_0 = false; // false = modulo 3 no topo, modulo 0 na base
constexpr bool DISPLAY_FLIP_X          = false; // inverte esquerda/direita no eixo de 8 LEDs

// =============================================================================
// Configuracao do Joystick (ADC 12 bits no ESP32)
// =============================================================================
constexpr uint8_t JOY_PIN_X  = 34;
constexpr uint8_t JOY_PIN_Y  = 35;
constexpr uint8_t JOY_PIN_SW = 25;

constexpr int JOY_CENTER    = 2048;
constexpr int JOY_DEADZONE  = 500;

// Ajuste de orientacao fisica do joystick
constexpr bool JOY_SWAP_XY  = false;
constexpr bool JOY_INVERT_X = false;
constexpr bool JOY_INVERT_Y = true;   // true = cima/baixo trocados em relacao ao padrao

// =============================================================================
// Temporizacao dos Controles (ms)
// =============================================================================
constexpr uint32_t INPUT_DAS_MS          = 220; // atraso antes de repetir lateralmente
constexpr uint32_t INPUT_ARR_MS          = 85;  // intervalo de repeticao lateral
constexpr uint32_t INPUT_DEBOUNCE_MS     = 30;  // debounce do botao SW
constexpr uint32_t INPUT_LONG_PRESS_MS   = 700; // segurar SW pausa/retoma o jogo
constexpr uint32_t GAMEOVER_RESTART_WAIT = 600; // trava rapida antes de permitir reinicio

// =============================================================================
// Regras e Velocidade do Tetris (ms)
// =============================================================================
constexpr uint32_t GRAVITY_START_MS      = 580; // queda inicial (nivel 1)
constexpr uint32_t GRAVITY_STEP_MS       = 45;  // reducao por nivel
constexpr uint32_t GRAVITY_MIN_MS        = 90;  // velocidade maxima
constexpr uint32_t SOFT_DROP_MS          = 55;  // queda acelerada segurando para baixo
constexpr uint32_t LINE_CLEAR_FLASH_MS   = 280; // duracao do piscar ao completar linha
constexpr uint8_t  LINES_PER_LEVEL       = 10;

// =============================================================================
// Buzzer
// =============================================================================
constexpr uint8_t  BUZZER_PIN         = 27;    // GPIO do buzzer (+ no pino, - no GND)
constexpr bool     BUZZER_PASSIVE     = true;  // true = buzzer PASSIVO (notas reais), false = ATIVO (so ritmo)
constexpr bool     BUZZER_ACTIVE_LOW  = false; // true se o modulo ativo liga com nivel LOW
constexpr uint16_t MUSIC_TEMPO_BPM    = 144;   // andamento base da musica
constexpr uint8_t  MUSIC_ARTICULATION = 88;    // % da nota que soa (o resto e pausa entre notas)

// =============================================================================
// Ranking Top 4 (Preferences / NVS) e Selecao de Iniciais no Joystick
// =============================================================================
constexpr uint8_t  RANKING_SIZE          = 4;
constexpr uint8_t  RANKING_NAME_LEN      = 3;
constexpr uint32_t NAME_ENTRY_REPEAT_MS  = 180; // repeticao ao segurar cima/baixo nas letras

// =============================================================================
// Wi-Fi Access Point & Painel Web
// =============================================================================
constexpr char     WIFI_AP_SSID[]        = "TETRIS-ESP32";
constexpr char     WIFI_AP_PASS[]        = "12345678";
constexpr uint8_t  WIFI_AP_CHANNEL       = 1;
constexpr uint8_t  WIFI_AP_MAX_CONN      = 4;
constexpr uint16_t WEB_SERVER_PORT       = 80;

// =============================================================================
// Serial
// =============================================================================
constexpr uint32_t SERIAL_BAUD           = 115200;

#endif // CONFIG_H
