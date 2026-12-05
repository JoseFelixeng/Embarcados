#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>
#include "TetrisGame.h"

struct NameEntryInput {
  int8_t moveCursor; // -1 = esquerda, 0 = parado, +1 = direita
  int8_t changeChar; // +1 = cima (avanca A->Z->0->9), -1 = baixo (volta)
  bool   confirm;    // pulso no botao SW para salvar
};

class Input {
public:
  void begin();
  GameInput poll(uint32_t nowMs, GameState state);
  NameEntryInput pollNameEntry(uint32_t nowMs);

private:
  int8_t   lastDirX_        = 0;
  int8_t   lastDirY_        = 0;
  uint32_t dasStartMs_      = 0;
  uint32_t lastRepeatMs_    = 0;
  uint32_t entryDasStartMs_ = 0;
  uint32_t entryRepeatMs_   = 0;

  bool     swRawLast_      = false;
  bool     swStableState_  = false;
  uint32_t swDebounceMs_   = 0;
  uint32_t swPressedAtMs_  = 0;
  bool     swLongFired_    = false;

  void readAxes(int8_t& dirX, int8_t& dirY) const;
  bool readButtonDebounced(uint32_t nowMs);
};

#endif // INPUT_H
