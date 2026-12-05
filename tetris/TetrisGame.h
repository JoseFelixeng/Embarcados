#ifndef TETRIS_GAME_H
#define TETRIS_GAME_H

#include <stdint.h>
#include "Config.h"
#include "Tetrominoes.h"

enum GameState : uint8_t {
  STATE_PLAYING = 0,
  STATE_LINE_CLEAR,
  STATE_PAUSED,
  STATE_GAME_OVER
};

struct GameInput {
  int8_t moveX;       // -1 = esquerda, 0 = parado, +1 = direita
  bool   rotate;      // pulso de rotacao (borda)
  bool   softDrop;    // true enquanto segura para baixo
  bool   togglePause; // pulso para pausar/retomar
  bool   restart;     // pulso para reiniciar (usado no Game Over)
};

class TetrisGame {
public:
  void begin(uint32_t nowMs, uint32_t seed);
  void reset(uint32_t nowMs);
  void update(uint32_t nowMs, const GameInput& input);

  // Preenche cada uma das 32 linhas com 8 bits (bit 7 = coluna 0 .. bit 0 = coluna 7)
  void getFrameBuffer(uint8_t outRows[BOARD_HEIGHT], uint32_t nowMs) const;

  GameState getState() const { return state_; }
  uint32_t  getScore() const { return score_; }
  uint16_t  getLines() const { return lines_; }
  uint8_t   getLevel() const { return level_; }
  uint8_t   getNextPiece() const;
  uint32_t  getGravityMs() const { return currentGravityMs(); }
  uint32_t  getStateChangedMs() const { return stateChangedMs_; }

  void deferRestart(uint32_t nowMs) { stateChangedMs_ = nowMs; }
  bool consumeStatsDirty();

private:
  uint8_t   board_[BOARD_HEIGHT];
  GameState state_;
  uint32_t  stateChangedMs_;

  uint8_t   pieceType_;
  uint8_t   pieceRot_;
  int8_t    pieceX_;
  int8_t    pieceY_;

  uint8_t   bag_[PIECE_COUNT];
  uint8_t   bagIndex_;
  uint32_t  rngState_;

  uint32_t  lastFallMs_;
  uint32_t  clearStartMs_;
  uint32_t  pendingClearMask_;

  uint32_t  score_;
  uint16_t  lines_;
  uint8_t   level_;
  bool      statsDirty_;

  uint32_t  nextRandom();
  void      refillBag();
  uint8_t   drawNextPiece();

  bool      canPlace(uint8_t type, uint8_t rot, int8_t posX, int8_t posY) const;
  bool      tryMove(int8_t dx, int8_t dy);
  bool      tryRotate();
  void      lockPiece();
  void      collapseClearedLines();
  void      spawnPiece();
  void      setState(GameState newState, uint32_t nowMs);
  uint32_t  currentGravityMs() const;
};

#endif // TETRIS_GAME_H
