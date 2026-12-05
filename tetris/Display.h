#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>
#include <MD_MAX72xx.h>
#include "Config.h"
#include "TetrisGame.h"

class Display {
public:
  Display();
  void begin();
  void runStartupTest();
  void render(const TetrisGame& game, uint32_t nowMs);
  void renderNameEntry(const char chars[RANKING_NAME_LEN + 1], uint8_t cursor, uint32_t nowMs);

private:
  MD_MAX72XX mx_;
  uint32_t   lastGameOverStepMs_ = 0;
  uint16_t   gameOverScrollY_    = 0;
  bool       wasGameOver_        = false;

  void setLogicalPixel(uint8_t x, uint8_t y, bool on);
  void drawBoard(const uint8_t rows[BOARD_HEIGHT]);
  void drawPauseOverlay(uint32_t nowMs);
  void drawGameOverScroll(uint32_t score, uint32_t nowMs);
  void drawGlyph5x7(char ch, int16_t topY);
};

#endif // DISPLAY_H
