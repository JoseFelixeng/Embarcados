#include "Input.h"
#include <Arduino.h>
#include "Config.h"

void Input::begin() {
  pinMode(JOY_PIN_SW, INPUT_PULLUP);
}

void Input::readAxes(int8_t& dirX, int8_t& dirY) const {
  int rawX = analogRead(JOY_PIN_X);
  int rawY = analogRead(JOY_PIN_Y);

  if (JOY_SWAP_XY) {
    int tmp = rawX;
    rawX = rawY;
    rawY = tmp;
  }

  dirX = 0;
  if (rawX > JOY_CENTER + JOY_DEADZONE) {
    dirX = 1;
  } else if (rawX < JOY_CENTER - JOY_DEADZONE) {
    dirX = -1;
  }
  if (JOY_INVERT_X) {
    dirX = -dirX;
  }

  dirY = 0;
  if (rawY > JOY_CENTER + JOY_DEADZONE) {
    dirY = 1;
  } else if (rawY < JOY_CENTER - JOY_DEADZONE) {
    dirY = -1;
  }
  if (JOY_INVERT_Y) {
    dirY = -dirY; // apos isso: +1 = cima, -1 = baixo
  }

  // Diagonais sao ignoradas: so vale um eixo por vez
  if (dirX != 0 && dirY != 0) {
    dirX = 0;
    dirY = 0;
  }
}

bool Input::readButtonDebounced(uint32_t nowMs) {
  const bool rawPressed = (digitalRead(JOY_PIN_SW) == LOW);
  if (rawPressed != swRawLast_) {
    swRawLast_ = rawPressed;
    swDebounceMs_ = nowMs;
  }
  if ((nowMs - swDebounceMs_) >= INPUT_DEBOUNCE_MS) {
    swStableState_ = rawPressed;
  }
  return swStableState_;
}

GameInput Input::poll(uint32_t nowMs, GameState state) {
  GameInput out = { 0, false, false, false, false };

  int8_t dirX = 0;
  int8_t dirY = 0;
  readAxes(dirX, dirY);

  const bool prevSw = swStableState_;
  const bool currSw = readButtonDebounced(nowMs);
  const bool swPressedEdge = (!prevSw && currSw);

  if (swPressedEdge) {
    swPressedAtMs_ = nowMs;
    swLongFired_ = false;
  }

  if (state == STATE_GAME_OVER) {
    if (swPressedEdge) {
      out.restart = true;
    }
    lastDirX_ = dirX;
    lastDirY_ = dirY;
    return out;
  }

  if (state == STATE_PAUSED) {
    if (swPressedEdge) {
      out.togglePause = true;
      swLongFired_ = true;
    }
    lastDirX_ = dirX;
    lastDirY_ = dirY;
    return out;
  }

  // Movimento lateral com DAS/ARR
  if (dirX != lastDirX_) {
    if (dirX != 0) {
      out.moveX = dirX;
      dasStartMs_ = nowMs;
      lastRepeatMs_ = nowMs;
    }
  } else if (dirX != 0) {
    if ((nowMs - dasStartMs_) >= INPUT_DAS_MS &&
        (nowMs - lastRepeatMs_) >= INPUT_ARR_MS) {
      out.moveX = dirX;
      lastRepeatMs_ = nowMs;
    }
  }

  // Cima no joystick ou toque no botao SW rotaciona a peca
  const bool upPressedEdge = (dirY == 1 && lastDirY_ != 1);
  if (upPressedEdge || swPressedEdge) {
    out.rotate = true;
  }

  // Segurar SW pausa o jogo
  if (currSw && !swLongFired_ && (nowMs - swPressedAtMs_) >= INPUT_LONG_PRESS_MS) {
    swLongFired_ = true;
    out.togglePause = true;
  }

  // Baixo acelera a queda (soft drop)
  out.softDrop = (dirY == -1);

  lastDirX_ = dirX;
  lastDirY_ = dirY;
  return out;
}

NameEntryInput Input::pollNameEntry(uint32_t nowMs) {
  NameEntryInput out = { 0, 0, false };

  int8_t dirX = 0;
  int8_t dirY = 0;
  readAxes(dirX, dirY);

  const bool prevSw = swStableState_;
  const bool currSw = readButtonDebounced(nowMs);
  const bool swPressedEdge = (!prevSw && currSw);

  if (swPressedEdge) {
    swPressedAtMs_ = nowMs;
    swLongFired_   = true;
    out.confirm    = true;
  }

  // Esquerda / Direita muda entre as 3 posicoes (por borda)
  if (dirX != lastDirX_ && dirX != 0) {
    out.moveCursor = dirX;
  }

  // Cima / Baixo muda a letra (A..Z..0..9) com repeticao suave ao segurar
  if (dirY != lastDirY_) {
    if (dirY != 0) {
      out.changeChar   = dirY;
      entryDasStartMs_ = nowMs;
      entryRepeatMs_   = nowMs;
    }
  } else if (dirY != 0) {
    if ((nowMs - entryDasStartMs_) >= INPUT_DAS_MS &&
        (nowMs - entryRepeatMs_) >= NAME_ENTRY_REPEAT_MS) {
      out.changeChar = dirY;
      entryRepeatMs_ = nowMs;
    }
  }

  lastDirX_ = dirX;
  lastDirY_ = dirY;
  return out;
}
