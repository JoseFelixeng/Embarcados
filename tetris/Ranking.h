#ifndef RANKING_H
#define RANKING_H

#include <stdint.h>
#include "Config.h"
#include "Input.h"

struct RankEntry {
  char     name[RANKING_NAME_LEN + 1]; // 3 caracteres + '\0'
  uint32_t score;
};

class Ranking {
public:
  void begin();

  // Verifica se a pontuacao entra no Top 4 (1..4) ou 0 se nao entra
  uint8_t qualifyPosition(uint32_t score) const;

  // Inicia o modo de entrada das 3 letras via joystick se a pontuacao qualificar
  bool startNameEntry(uint32_t score, uint32_t nowMs);

  // Atualiza a selecao das letras. Retorna true no instante em que o usuario confirma (SW)
  bool updateNameEntry(uint32_t nowMs, const NameEntryInput& in);

  bool      isEnteringName() const { return enteringName_; }
  uint8_t   getPendingPosition() const { return pendingPos_; }
  uint32_t  getPendingScore() const { return pendingScore_; }
  uint8_t   getCursor() const { return cursor_; }
  const char* getEntryChars() const { return entryChars_; }

  const RankEntry& getEntry(uint8_t index) const;
  void logToSerial() const;

private:
  RankEntry entries_[RANKING_SIZE];

  bool      enteringName_   = false;
  uint8_t   pendingPos_     = 0;
  uint32_t  pendingScore_   = 0;
  uint32_t  entryStartedMs_ = 0;
  uint8_t   cursor_         = 0;
  uint8_t   charIdx_[RANKING_NAME_LEN];
  char      entryChars_[RANKING_NAME_LEN + 1];

  void loadFromNvs();
  void saveToNvs();
  void syncEntryChars();
  static bool isValidChar(char ch);
};

#endif // RANKING_H
