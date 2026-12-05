#include "TetrisGame.h"

namespace {
constexpr uint8_t FULL_ROW_MASK = 0xFF;

uint8_t colBit(int8_t x) {
  return static_cast<uint8_t>(0x80U >> x);
}
} // namespace

void TetrisGame::begin(uint32_t nowMs, uint32_t seed) {
  rngState_ = (seed != 0U) ? seed : 0xA5A5F123U;
  reset(nowMs);
}

void TetrisGame::reset(uint32_t nowMs) {
  for (uint8_t y = 0; y < BOARD_HEIGHT; ++y) {
    board_[y] = 0;
  }

  score_ = 0;
  lines_ = 0;
  level_ = 1;
  pendingClearMask_ = 0;
  lastFallMs_ = nowMs;
  clearStartMs_ = nowMs;
  statsDirty_ = true;

  refillBag();
  setState(STATE_PLAYING, nowMs);
  spawnPiece();
}

void TetrisGame::setState(GameState newState, uint32_t nowMs) {
  state_ = newState;
  stateChangedMs_ = nowMs;
}

uint32_t TetrisGame::nextRandom() {
  uint32_t x = rngState_;
  x ^= x << 13;
  x ^= x >> 17;
  x ^= x << 5;
  rngState_ = x;
  return x;
}

void TetrisGame::refillBag() {
  for (uint8_t i = 0; i < PIECE_COUNT; ++i) {
    bag_[i] = i;
  }
  for (uint8_t i = PIECE_COUNT - 1; i > 0; --i) {
    uint8_t j = static_cast<uint8_t>(nextRandom() % (i + 1U));
    uint8_t tmp = bag_[i];
    bag_[i] = bag_[j];
    bag_[j] = tmp;
  }
  bagIndex_ = 0;
}

uint8_t TetrisGame::drawNextPiece() {
  if (bagIndex_ >= PIECE_COUNT) {
    refillBag();
  }
  const uint8_t piece = bag_[bagIndex_++];
  if (bagIndex_ >= PIECE_COUNT) {
    refillBag();
  }
  return piece;
}

uint8_t TetrisGame::getNextPiece() const {
  return bag_[bagIndex_ % PIECE_COUNT];
}

bool TetrisGame::canPlace(uint8_t type, uint8_t rot, int8_t posX, int8_t posY) const {
  const uint16_t mask = getTetrominoMask(type, rot);

  for (uint8_t r = 0; r < 4; ++r) {
    for (uint8_t c = 0; c < 4; ++c) {
      if (!isTetrominoCell(mask, r, c)) {
        continue;
      }

      const int8_t bx = posX + static_cast<int8_t>(c);
      const int8_t by = posY + static_cast<int8_t>(r);

      if (bx < 0 || bx >= static_cast<int8_t>(BOARD_WIDTH)) {
        return false;
      }
      if (by < 0 || by >= static_cast<int8_t>(BOARD_HEIGHT)) {
        return false;
      }
      if ((board_[by] & colBit(bx)) != 0) {
        return false;
      }
    }
  }
  return true;
}

bool TetrisGame::tryMove(int8_t dx, int8_t dy) {
  if (canPlace(pieceType_, pieceRot_, pieceX_ + dx, pieceY_ + dy)) {
    pieceX_ += dx;
    pieceY_ += dy;
    return true;
  }
  return false;
}

bool TetrisGame::tryRotate() {
  if (pieceType_ == PIECE_O) {
    return true;
  }

  const uint8_t nextRot = (pieceRot_ + 1U) & 0x03U;
  const int8_t wallKicks[5] = { 0, -1, 1, -2, 2 };

  for (uint8_t i = 0; i < 5; ++i) {
    const int8_t candidateX = pieceX_ + wallKicks[i];
    if (canPlace(pieceType_, nextRot, candidateX, pieceY_)) {
      pieceRot_ = nextRot;
      pieceX_ = candidateX;
      return true;
    }
  }
  return false;
}

void TetrisGame::lockPiece() {
  const uint16_t mask = getTetrominoMask(pieceType_, pieceRot_);

  for (uint8_t r = 0; r < 4; ++r) {
    for (uint8_t c = 0; c < 4; ++c) {
      if (!isTetrominoCell(mask, r, c)) {
        continue;
      }
      const int8_t bx = pieceX_ + static_cast<int8_t>(c);
      const int8_t by = pieceY_ + static_cast<int8_t>(r);
      if (bx >= 0 && bx < static_cast<int8_t>(BOARD_WIDTH) &&
          by >= 0 && by < static_cast<int8_t>(BOARD_HEIGHT)) {
        board_[by] |= colBit(bx);
      }
    }
  }

  pendingClearMask_ = 0;
  for (uint8_t y = 0; y < BOARD_HEIGHT; ++y) {
    if (board_[y] == FULL_ROW_MASK) {
      pendingClearMask_ |= (1UL << y);
    }
  }

  if (pendingClearMask_ != 0U) {
    clearStartMs_ = lastFallMs_;
    setState(STATE_LINE_CLEAR, lastFallMs_);
  } else {
    spawnPiece();
  }
}

void TetrisGame::collapseClearedLines() {
  uint8_t clearedCount = 0;
  int8_t writeRow = static_cast<int8_t>(BOARD_HEIGHT) - 1;

  for (int8_t readRow = static_cast<int8_t>(BOARD_HEIGHT) - 1; readRow >= 0; --readRow) {
    if ((pendingClearMask_ & (1UL << readRow)) != 0U) {
      ++clearedCount;
    } else {
      board_[writeRow--] = board_[readRow];
    }
  }

  while (writeRow >= 0) {
    board_[writeRow--] = 0;
  }

  if (clearedCount > 0) {
    static constexpr uint16_t LINE_POINTS[5] = { 0, 100, 300, 500, 800 };
    const uint8_t idx = (clearedCount <= 4) ? clearedCount : 4;
    score_ += static_cast<uint32_t>(LINE_POINTS[idx]) * level_;
    lines_ += clearedCount;
    level_ = static_cast<uint8_t>(1U + (lines_ / LINES_PER_LEVEL));
    statsDirty_ = true;
  }

  pendingClearMask_ = 0;
}

void TetrisGame::spawnPiece() {
  pieceType_ = drawNextPiece();
  pieceRot_ = 0;
  pieceX_ = 2;
  pieceY_ = 0;

  if (!canPlace(pieceType_, pieceRot_, pieceX_, pieceY_)) {
    setState(STATE_GAME_OVER, lastFallMs_);
    statsDirty_ = true;
  }
}

uint32_t TetrisGame::currentGravityMs() const {
  const uint32_t reduction = static_cast<uint32_t>(level_ - 1U) * GRAVITY_STEP_MS;
  if (reduction >= GRAVITY_START_MS) {
    return GRAVITY_MIN_MS;
  }
  const uint32_t interval = GRAVITY_START_MS - reduction;
  return (interval < GRAVITY_MIN_MS) ? GRAVITY_MIN_MS : interval;
}

void TetrisGame::update(uint32_t nowMs, const GameInput& input) {
  if (state_ == STATE_GAME_OVER) {
    if (input.restart && (nowMs - stateChangedMs_) >= GAMEOVER_RESTART_WAIT) {
      reset(nowMs);
    }
    return;
  }

  if (input.togglePause) {
    if (state_ == STATE_PLAYING) {
      setState(STATE_PAUSED, nowMs);
      return;
    }
    if (state_ == STATE_PAUSED) {
      lastFallMs_ = nowMs;
      setState(STATE_PLAYING, nowMs);
      return;
    }
  }

  if (state_ == STATE_PAUSED) {
    return;
  }

  if (state_ == STATE_LINE_CLEAR) {
    if ((nowMs - clearStartMs_) >= LINE_CLEAR_FLASH_MS) {
      collapseClearedLines();
      lastFallMs_ = nowMs;
      setState(STATE_PLAYING, nowMs);
      spawnPiece();
    }
    return;
  }

  // STATE_PLAYING
  if (input.moveX != 0) {
    tryMove(input.moveX, 0);
  }
  if (input.rotate) {
    tryRotate();
  }

  const uint32_t normalMs = currentGravityMs();
  const uint32_t fallInterval =
      (input.softDrop && SOFT_DROP_MS < normalMs) ? SOFT_DROP_MS : normalMs;

  if ((nowMs - lastFallMs_) >= fallInterval) {
    lastFallMs_ = nowMs;
    if (tryMove(0, 1)) {
      if (input.softDrop) {
        score_ += 1U;
      }
    } else {
      lockPiece();
    }
  }
}

void TetrisGame::getFrameBuffer(uint8_t outRows[BOARD_HEIGHT], uint32_t nowMs) const {
  for (uint8_t y = 0; y < BOARD_HEIGHT; ++y) {
    outRows[y] = board_[y];
  }

  if (state_ == STATE_LINE_CLEAR) {
    const bool showFlash = (((nowMs - clearStartMs_) / 70U) % 2U) == 0U;
    for (uint8_t y = 0; y < BOARD_HEIGHT; ++y) {
      if ((pendingClearMask_ & (1UL << y)) != 0U) {
        outRows[y] = showFlash ? FULL_ROW_MASK : 0x00;
      }
    }
    return;
  }

  if (state_ == STATE_PLAYING || state_ == STATE_PAUSED) {
    const uint16_t mask = getTetrominoMask(pieceType_, pieceRot_);
    for (uint8_t r = 0; r < 4; ++r) {
      for (uint8_t c = 0; c < 4; ++c) {
        if (!isTetrominoCell(mask, r, c)) {
          continue;
        }
        const int8_t bx = pieceX_ + static_cast<int8_t>(c);
        const int8_t by = pieceY_ + static_cast<int8_t>(r);
        if (bx >= 0 && bx < static_cast<int8_t>(BOARD_WIDTH) &&
            by >= 0 && by < static_cast<int8_t>(BOARD_HEIGHT)) {
          outRows[by] |= colBit(bx);
        }
      }
    }
  }
}

bool TetrisGame::consumeStatsDirty() {
  const bool wasDirty = statsDirty_;
  statsDirty_ = false;
  return wasDirty;
}
