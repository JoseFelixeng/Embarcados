#include "Ranking.h"
#include <Arduino.h>
#include <Preferences.h>
#include <stdio.h>
#include <string.h>

namespace {
constexpr char    NVS_NAMESPACE[] = "tetris_top4";
constexpr char    CHARSET[]       = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
constexpr uint8_t CHARSET_LEN     = sizeof(CHARSET) - 1; // 36 caracteres
} // namespace

bool Ranking::isValidChar(char ch) {
  return (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
}

void Ranking::begin() {
  for (uint8_t i = 0; i < RANKING_SIZE; ++i) {
    entries_[i].name[0] = '\0';
    entries_[i].score   = 0;
  }
  for (uint8_t i = 0; i < RANKING_NAME_LEN; ++i) {
    charIdx_[i] = 0;
  }
  syncEntryChars();
  loadFromNvs();
}

void Ranking::loadFromNvs() {
  Preferences prefs;
  if (!prefs.begin(NVS_NAMESPACE, true)) {
    return;
  }

  for (uint8_t i = 0; i < RANKING_SIZE; ++i) {
    char keyName[4];
    char keyScore[4];
    snprintf(keyName, sizeof(keyName), "n%u", i);
    snprintf(keyScore, sizeof(keyScore), "s%u", i);

    const uint32_t score = prefs.getUInt(keyScore, 0U);
    String savedName     = prefs.getString(keyName, "");

    entries_[i].score = score;
    if (score == 0U) {
      entries_[i].name[0] = '\0';
      continue;
    }

    uint8_t outLen = 0;
    for (size_t k = 0; k < savedName.length() && outLen < RANKING_NAME_LEN; ++k) {
      char ch = savedName[k];
      if (ch >= 'a' && ch <= 'z') {
        ch = static_cast<char>(ch - 'a' + 'A');
      }
      if (isValidChar(ch)) {
        entries_[i].name[outLen++] = ch;
      }
    }
    while (outLen < RANKING_NAME_LEN) {
      entries_[i].name[outLen++] = 'A';
    }
    entries_[i].name[RANKING_NAME_LEN] = '\0';
  }

  prefs.end();
}

void Ranking::saveToNvs() {
  Preferences prefs;
  if (!prefs.begin(NVS_NAMESPACE, false)) {
    return;
  }

  for (uint8_t i = 0; i < RANKING_SIZE; ++i) {
    char keyName[4];
    char keyScore[4];
    snprintf(keyName, sizeof(keyName), "n%u", i);
    snprintf(keyScore, sizeof(keyScore), "s%u", i);

    prefs.putString(keyName, entries_[i].name);
    prefs.putUInt(keyScore, entries_[i].score);
  }

  prefs.end();
}

void Ranking::syncEntryChars() {
  for (uint8_t i = 0; i < RANKING_NAME_LEN; ++i) {
    entryChars_[i] = CHARSET[charIdx_[i] % CHARSET_LEN];
  }
  entryChars_[RANKING_NAME_LEN] = '\0';
}

uint8_t Ranking::qualifyPosition(uint32_t score) const {
  if (score == 0U) {
    return 0;
  }
  for (uint8_t i = 0; i < RANKING_SIZE; ++i) {
    if (score > entries_[i].score) {
      return i + 1U;
    }
  }
  return 0;
}

bool Ranking::startNameEntry(uint32_t score, uint32_t nowMs) {
  const uint8_t pos = qualifyPosition(score);
  if (pos == 0U) {
    enteringName_ = false;
    return false;
  }

  enteringName_   = true;
  pendingPos_     = pos;
  pendingScore_   = score;
  entryStartedMs_ = nowMs;
  cursor_         = 0;

  for (uint8_t i = 0; i < RANKING_NAME_LEN; ++i) {
    charIdx_[i] = 0; // Inicia em "AAA"
  }
  syncEntryChars();
  return true;
}

bool Ranking::updateNameEntry(uint32_t nowMs, const NameEntryInput& in) {
  if (!enteringName_) {
    return false;
  }

  // Trava breve apos o Game Over para evitar salvar "AAA" por acidente
  if ((nowMs - entryStartedMs_) < GAMEOVER_RESTART_WAIT) {
    return false;
  }

  if (in.moveCursor < 0 && cursor_ > 0) {
    --cursor_;
  } else if (in.moveCursor > 0 && cursor_ + 1U < RANKING_NAME_LEN) {
    ++cursor_;
  }

  if (in.changeChar > 0) {
    charIdx_[cursor_] = static_cast<uint8_t>((charIdx_[cursor_] + 1U) % CHARSET_LEN);
    syncEntryChars();
  } else if (in.changeChar < 0) {
    charIdx_[cursor_] = static_cast<uint8_t>((charIdx_[cursor_] + CHARSET_LEN - 1U) % CHARSET_LEN);
    syncEntryChars();
  }

  if (in.confirm) {
    const uint8_t insertIdx = pendingPos_ - 1U;
    if (insertIdx < RANKING_SIZE) {
      for (int8_t i = static_cast<int8_t>(RANKING_SIZE) - 1; i > static_cast<int8_t>(insertIdx); --i) {
        entries_[i] = entries_[i - 1];
      }
      memcpy(entries_[insertIdx].name, entryChars_, RANKING_NAME_LEN + 1);
      entries_[insertIdx].score = pendingScore_;
      saveToNvs();
    }

    enteringName_ = false;
    pendingPos_   = 0;
    pendingScore_ = 0;
    logToSerial();
    return true;
  }

  return false;
}

const RankEntry& Ranking::getEntry(uint8_t index) const {
  return entries_[(index < RANKING_SIZE) ? index : (RANKING_SIZE - 1U)];
}

void Ranking::logToSerial() const {
  Serial.println("=== TOP 4 (Preferences/NVS) ===");
  for (uint8_t i = 0; i < RANKING_SIZE; ++i) {
    Serial.print(i + 1U);
    Serial.print("o: ");
    if (entries_[i].score > 0U) {
      Serial.print(entries_[i].name);
      Serial.print(" - ");
      Serial.println(entries_[i].score);
    } else {
      Serial.println("---");
    }
  }
}
