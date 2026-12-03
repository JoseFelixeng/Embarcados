#include "Display.h"
#include <Arduino.h>
#include <SPI.h>
#include <stdio.h>

namespace {
struct Glyph5x7 {
  char    ch;
  uint8_t rows[7]; // 5 bits menos significativos por linha (bit 4 = esquerda .. bit 0 = direita)
};

constexpr Glyph5x7 FONT_5X7[] = {
  { '0', { 0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E } },
  { '1', { 0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E } },
  { '2', { 0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F } },
  { '3', { 0x1F, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0E } },
  { '4', { 0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02 } },
  { '5', { 0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E } },
  { '6', { 0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E } },
  { '7', { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08 } },
  { '8', { 0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E } },
  { '9', { 0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C } },
  { 'A', { 0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 } },
  { 'E', { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F } },
  { 'G', { 0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E } },
  { 'M', { 0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11 } },
  { 'O', { 0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E } },
  { 'P', { 0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10 } },
  { 'R', { 0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11 } },
  { 'S', { 0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E } },
  { 'T', { 0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 } },
  { 'V', { 0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04 } }
};

const uint8_t* findGlyph(char ch) {
  for (uint8_t i = 0; i < sizeof(FONT_5X7) / sizeof(FONT_5X7[0]); ++i) {
    if (FONT_5X7[i].ch == ch) {
      return FONT_5X7[i].rows;
    }
  }
  return nullptr;
}
} // namespace

Display::Display()
  : mx_(DISPLAY_HARDWARE_TYPE, DISPLAY_CS_PIN, DISPLAY_MAX_DEVICES) {}

void Display::begin() {
  mx_.begin();
  mx_.control(MD_MAX72XX::INTENSITY, DISPLAY_INTENSITY);
  mx_.control(MD_MAX72XX::UPDATE, MD_MAX72XX::OFF);
  mx_.clear();
  mx_.update();
}

void Display::runStartupTest() {
  mx_.control(MD_MAX72XX::TEST, MD_MAX72XX::ON);
  delay(400);
  mx_.control(MD_MAX72XX::TEST, MD_MAX72XX::OFF);
  mx_.clear();
  mx_.update();
}

void Display::setLogicalPixel(uint8_t x, uint8_t y, bool on) {
  if (x >= BOARD_WIDTH || y >= BOARD_HEIGHT) {
    return;
  }
  const uint8_t col = DISPLAY_TOP_AT_MODULE_0 ? y : (BOARD_HEIGHT - 1U - y);
  const uint8_t row = DISPLAY_FLIP_X ? x : (BOARD_WIDTH - 1U - x);
  mx_.setPoint(row, col, on);
}

void Display::drawBoard(const uint8_t rows[BOARD_HEIGHT]) {
  for (uint8_t y = 0; y < BOARD_HEIGHT; ++y) {
    const uint8_t rowBits = rows[y];
    if (rowBits == 0) {
      continue;
    }
    for (uint8_t x = 0; x < BOARD_WIDTH; ++x) {
      if ((rowBits & static_cast<uint8_t>(0x80U >> x)) != 0U) {
        setLogicalPixel(x, y, true);
      }
    }
  }
}

void Display::drawPauseOverlay(uint32_t nowMs) {
  // Pisca um simbolo de pausa "||" no centro da matriz
  if (((nowMs / 400U) % 2U) == 0U) {
    for (uint8_t y = 11; y <= 20; ++y) {
      setLogicalPixel(1, y, true);
      setLogicalPixel(2, y, true);
      setLogicalPixel(5, y, true);
      setLogicalPixel(6, y, true);
    }
  }
}

void Display::drawGlyph5x7(char ch, int16_t topY) {
  const uint8_t* glyph = findGlyph(ch);
  if (glyph == nullptr) {
    return;
  }
  constexpr uint8_t X_OFFSET = 1; // centraliza 5 colunas na largura de 8 LEDs
  for (uint8_t r = 0; r < 7; ++r) {
    const int16_t py = topY + static_cast<int16_t>(r);
    if (py < 0 || py >= static_cast<int16_t>(BOARD_HEIGHT)) {
      continue;
    }
    const uint8_t bits = glyph[r];
    for (uint8_t c = 0; c < 5; ++c) {
      if ((bits & (0x10U >> c)) != 0U) {
        setLogicalPixel(X_OFFSET + c, static_cast<uint8_t>(py), true);
      }
    }
  }
}

void Display::drawGameOverScroll(uint32_t score, uint32_t nowMs) {
  char msg[32];
  snprintf(msg, sizeof(msg), "GAME OVER PTS %lu   ", static_cast<unsigned long>(score));

  // Calcula altura total do texto em pixels (8 px por letra, 4 px por espaco)
  uint16_t totalHeight = 0;
  for (uint8_t i = 0; msg[i] != '\0'; ++i) {
    totalHeight += (msg[i] == ' ') ? 4U : 8U;
  }

  if ((nowMs - lastGameOverStepMs_) >= 75U) {
    lastGameOverStepMs_ = nowMs;
    gameOverScrollY_ = (gameOverScrollY_ + 1U) % totalHeight;
  }

  int16_t cursorY = static_cast<int16_t>(BOARD_HEIGHT) - static_cast<int16_t>(gameOverScrollY_);
  for (uint8_t pass = 0; pass < 2; ++pass) {
    for (uint8_t i = 0; msg[i] != '\0'; ++i) {
      const uint8_t charH = (msg[i] == ' ') ? 4U : 8U;
      if (msg[i] != ' ' && cursorY + 7 > 0 && cursorY < static_cast<int16_t>(BOARD_HEIGHT)) {
        drawGlyph5x7(msg[i], cursorY);
      }
      cursorY += charH;
    }
  }
}

void Display::render(const TetrisGame& game, uint32_t nowMs) {
  mx_.clear();

  const GameState state = game.getState();
  if (state == STATE_GAME_OVER) {
    if (!wasGameOver_) {
      wasGameOver_ = true;
      gameOverScrollY_ = 0;
      lastGameOverStepMs_ = nowMs;
    }
    drawGameOverScroll(game.getScore(), nowMs);
  } else {
    wasGameOver_ = false;
    if (state == STATE_PAUSED) {
      drawPauseOverlay(nowMs);
    } else {
      uint8_t rows[BOARD_HEIGHT];
      game.getFrameBuffer(rows, nowMs);
      drawBoard(rows);
    }
  }

  mx_.update();
}
