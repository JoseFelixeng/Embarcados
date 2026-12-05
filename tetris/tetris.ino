#include <Arduino.h>
#include "Config.h"
#include "Audio.h"
#include "Display.h"
#include "Input.h"
#include "Ranking.h"
#include "TetrisGame.h"
#include "WebDashboard.h"

Audio        audio;
Display      display;
Input        input;
TetrisGame   game;
Ranking      ranking;
WebDashboard web;

GameState lastLoggedState = STATE_PLAYING;

void logGameStats() {
  Serial.print("Pontos: ");
  Serial.print(game.getScore());
  Serial.print(" | Linhas: ");
  Serial.print(game.getLines());
  Serial.print(" | Nivel: ");
  Serial.println(game.getLevel());
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  Serial.println("=== TETRIS ESP32 (32x8 MAX7219) ===");

  display.begin();
  display.runStartupTest();
  input.begin();
  ranking.begin();
  ranking.logToSerial();

  const uint32_t seed = esp_random() ^
                        static_cast<uint32_t>(analogRead(JOY_PIN_X)) ^
                        static_cast<uint32_t>(analogRead(JOY_PIN_Y)) ^
                        micros();

  audio.begin();
  game.begin(millis(), seed);
  lastLoggedState = game.getState();

  web.begin(&game, &ranking);
  audio.startMusic(millis());

  Serial.println("Controles: Esq/Dir = mover | Baixo = acelerar | Cima ou SW = girar");
  Serial.println("Segurar SW = pausar | SW no Game Over = reiniciar");
}

void loop() {
  const uint32_t now = millis();

  web.update();
  audio.update(now);
  audio.setLevel(game.getLevel());

  if (ranking.isEnteringName()) {
    const NameEntryInput entryIn = input.pollNameEntry(now);
    if (ranking.updateNameEntry(now, entryIn)) {
      game.deferRestart(now);
      audio.playEffect(EFFECT_LINE_CLEAR, now);
      display.render(game, now);
      Serial.println("Recorde salvo! Pressione o botao SW para reiniciar.");
    } else {
      display.renderNameEntry(ranking.getEntryChars(), ranking.getCursor(), now);
    }
  } else {
    const GameInput cmd = input.poll(now, game.getState());
    game.update(now, cmd);
    display.render(game, now);
  }

  const GameState currState = game.getState();
  if (currState != lastLoggedState) {
    if (currState == STATE_PAUSED) {
      Serial.println("Jogo PAUSADO");
      audio.pauseMusic();
    } else if (currState == STATE_PLAYING && lastLoggedState == STATE_PAUSED) {
      Serial.println("Jogo RETOMADO");
      audio.resumeMusic(now);
    } else if (currState == STATE_GAME_OVER) {
      Serial.println("--- GAME OVER ---");
      logGameStats();
      audio.stopMusic();
      audio.playEffect(EFFECT_GAME_OVER, now);

      if (ranking.startNameEntry(game.getScore(), now)) {
        Serial.println("NOVO RECORDE! Cima/Baixo = letra (A-Z, 0-9) | Esq/Dir = posicao | SW = salvar");
      } else {
        Serial.println("Pressione o botao SW para reiniciar.");
      }
    } else if (currState == STATE_PLAYING && lastLoggedState == STATE_GAME_OVER) {
      audio.startMusic(now);
    } else if (currState == STATE_LINE_CLEAR) {
      audio.playEffect(EFFECT_LINE_CLEAR, now);
    }
    lastLoggedState = currState;
  }

  if (game.consumeStatsDirty() && currState != STATE_GAME_OVER) {
    logGameStats();
  }

  delay(2);
}
