#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>
#include "TetrisGame.h"

class Input {
public:
  void begin();
  GameInput poll(uint32_t nowMs, GameState state);

private:
  int8_t   lastDirX_       = 0;
  int8_t   lastDirY_       = 0;
  uint32_t dasStartMs_     = 0;
  uint32_t lastRepeatMs_   = 0;

  bool     swRawLast_      = false;
  bool     swStableState_  = false;
  uint32_t swDebounceMs_   = 0;
  uint32_t swPressedAtMs_  = 0;
  bool     swLongFired_    = false;

  void readAxes(int8_t& dirX, int8_t& dirY) const;
  bool readButtonDebounced(uint32_t nowMs);
};

#endif // INPUT_H
