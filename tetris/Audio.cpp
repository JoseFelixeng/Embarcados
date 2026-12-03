#include "Audio.h"
#include <Arduino.h>

namespace {

// Prefixo NOTE_ para nao colidir com A0..A19 (pinos analogicos) do ESP32
constexpr uint16_t NOTE_REST = 0;
constexpr uint16_t NOTE_C5  = 523;
constexpr uint16_t NOTE_E5  = 659;
constexpr uint16_t NOTE_G5  = 784;
constexpr uint16_t NOTE_C6  = 1047;
constexpr uint16_t NOTE_GS4 = 415;
constexpr uint16_t NOTE_A4  = 440;
constexpr uint16_t NOTE_B4  = 494;
constexpr uint16_t NOTE_D5  = 587;
constexpr uint16_t NOTE_F5  = 698;
constexpr uint16_t NOTE_GS5 = 831;
constexpr uint16_t NOTE_A5  = 880;
constexpr uint16_t NOTE_AS4 = 466;
constexpr uint16_t NOTE_G4  = 392;
constexpr uint16_t NOTE_E4  = 330;

// Tema A do Tetris (Korobeiniki), partes A e B
constexpr Note THEME_A[] = {
  // Parte A
  { NOTE_E5, 4 }, { NOTE_B4, 8 }, { NOTE_C5, 8 }, { NOTE_D5, 4 }, { NOTE_C5, 8 }, { NOTE_B4, 8 },
  { NOTE_A4, 4 }, { NOTE_A4, 8 }, { NOTE_C5, 8 }, { NOTE_E5, 4 }, { NOTE_D5, 8 }, { NOTE_C5, 8 },
  { NOTE_B4, -4 }, { NOTE_C5, 8 }, { NOTE_D5, 4 }, { NOTE_E5, 4 },
  { NOTE_C5, 4 }, { NOTE_A4, 4 }, { NOTE_A4, 8 }, { NOTE_A4, 4 }, { NOTE_B4, 8 }, { NOTE_C5, 8 },

  { NOTE_D5, -4 }, { NOTE_F5, 8 }, { NOTE_A5, 4 }, { NOTE_G5, 8 }, { NOTE_F5, 8 },
  { NOTE_E5, -4 }, { NOTE_C5, 8 }, { NOTE_E5, 4 }, { NOTE_D5, 8 }, { NOTE_C5, 8 },
  { NOTE_B4, 4 }, { NOTE_B4, 8 }, { NOTE_C5, 8 }, { NOTE_D5, 4 }, { NOTE_E5, 4 },
  { NOTE_C5, 4 }, { NOTE_A4, 4 }, { NOTE_A4, 4 }, { NOTE_REST, 4 },

  // Parte B
  { NOTE_E5, 2 }, { NOTE_C5, 2 }, { NOTE_D5, 2 }, { NOTE_B4, 2 },
  { NOTE_C5, 2 }, { NOTE_A4, 2 }, { NOTE_GS4, 2 }, { NOTE_B4, 4 }, { NOTE_REST, 8 },
  { NOTE_E5, 2 }, { NOTE_C5, 2 }, { NOTE_D5, 2 }, { NOTE_B4, 2 },
  { NOTE_C5, 4 }, { NOTE_E5, 4 }, { NOTE_A5, 2 }, { NOTE_GS5, 2 }, { NOTE_REST, 4 }
};

// Arpejo ascendente curto (4 x ~70 ms) ao completar linha
constexpr Note SFX_LINE_CLEAR[] = {
  { NOTE_C5, 24 }, { NOTE_E5, 24 }, { NOTE_G5, 24 }, { NOTE_C6, 24 }
};

// Melodia descendente no Game Over
constexpr Note SFX_GAME_OVER[] = {
  { NOTE_C5, 8 }, { NOTE_B4, 8 }, { NOTE_AS4, 8 }, { NOTE_A4, 8 },
  { NOTE_G4, 4 }, { NOTE_E4, 2 }
};

template <typename T, size_t N>
constexpr uint8_t countOf(const T (&)[N]) { return static_cast<uint8_t>(N); }

} // namespace

void Audio::begin() {
  if (BUZZER_PASSIVE) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
    ledcAttach(BUZZER_PIN, 2000, 8);
#else
    ledcSetup(0, 2000, 8);
    ledcAttachPin(BUZZER_PIN, 0);
#endif
  } else {
    pinMode(BUZZER_PIN, OUTPUT);
  }
  curFreq_ = 0xFFFF;
  setTone(0);

  music_.notes  = THEME_A;
  music_.len    = countOf(THEME_A);
  music_.loop   = true;
  music_.scaled = true;

  effect_.loop   = false;
  effect_.scaled = false;
}

void Audio::setTone(uint16_t freq) {
  if (freq == curFreq_) {
    return;
  }
  curFreq_ = freq;

  if (BUZZER_PASSIVE) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
    ledcWriteTone(BUZZER_PIN, freq);
#else
    ledcWriteTone(0, freq);
#endif
  } else {
    const bool on = (freq != 0);
    digitalWrite(BUZZER_PIN, (on != BUZZER_ACTIVE_LOW) ? HIGH : LOW);
  }
}

uint32_t Audio::noteDuration(const Note& n, bool scaled) const {
  const uint32_t whole = 240000UL / MUSIC_TEMPO_BPM; // semibreve em ms
  const uint8_t  d = static_cast<uint8_t>(n.div < 0 ? -n.div : n.div);
  uint32_t dur = whole / (d == 0 ? 4 : d);
  if (n.div < 0) {
    dur += dur / 2;
  }
  if (scaled) {
    dur = (dur * 100UL) / speedPct_;
  }
  return dur;
}

void Audio::startNote(Player& p, uint32_t nowMs) {
  const Note& n = p.notes[p.idx];
  p.noteStartMs = nowMs;
  p.noteDurMs   = noteDuration(n, p.scaled);
  setTone(n.freq);
}

// Retorna false quando uma sequencia sem loop termina
bool Audio::tick(Player& p, uint32_t nowMs) {
  const uint32_t elapsed = nowMs - p.noteStartMs;

  if (elapsed >= p.noteDurMs) {
    ++p.idx;
    if (p.idx >= p.len) {
      if (!p.loop) {
        p.active = false;
        setTone(0);
        return false;
      }
      p.idx = 0;
    }
    // Encadeia a proxima nota sem acumular atraso
    uint32_t next = p.noteStartMs + p.noteDurMs;
    if ((nowMs - next) > 60U) {
      next = nowMs;
    }
    startNote(p, next);
    return true;
  }

  // Pequena pausa no fim da nota separa notas repetidas (essencial no buzzer ativo)
  if (elapsed >= (p.noteDurMs * MUSIC_ARTICULATION) / 100U) {
    setTone(0);
  }
  return true;
}

void Audio::update(uint32_t nowMs) {
  if (effect_.active) {
    if (!tick(effect_, nowMs) && musicPlaying_) {
      startNote(music_, nowMs); // efeito acabou: volta a musica
    }
    return;
  }
  if (musicPlaying_) {
    tick(music_, nowMs);
  }
}

void Audio::startMusic(uint32_t nowMs) {
  effect_.active = false;
  music_.idx     = 0;
  music_.active  = true;
  musicPlaying_  = true;
  startNote(music_, nowMs);
}

void Audio::pauseMusic() {
  musicPlaying_  = false;
  effect_.active = false;
  setTone(0);
}

void Audio::resumeMusic(uint32_t nowMs) {
  musicPlaying_ = true;
  startNote(music_, nowMs);
}

void Audio::stopMusic() {
  musicPlaying_ = false;
  if (!effect_.active) {
    setTone(0);
  }
}

void Audio::playEffect(AudioEffect effect, uint32_t nowMs) {
  switch (effect) {
    case EFFECT_LINE_CLEAR:
      effect_.notes = SFX_LINE_CLEAR;
      effect_.len   = countOf(SFX_LINE_CLEAR);
      break;
    case EFFECT_GAME_OVER:
      effect_.notes = SFX_GAME_OVER;
      effect_.len   = countOf(SFX_GAME_OVER);
      break;
  }
  effect_.idx    = 0;
  effect_.active = true;
  startNote(effect_, nowMs);
}

void Audio::setLevel(uint8_t level) {
  uint16_t pct = 100U + static_cast<uint16_t>(level > 0 ? level - 1U : 0U) * 8U;
  if (pct > 220U) {
    pct = 220U;
  }
  speedPct_ = pct;
}
