#ifndef AUDIO_H
#define AUDIO_H

#include <stdint.h>
#include "Config.h"

enum AudioEffect : uint8_t {
  EFFECT_LINE_CLEAR = 0,
  EFFECT_GAME_OVER
};

// freq em Hz (0 = pausa). div = divisor da semibreve (4 = seminima, 8 = colcheia);
// valor negativo = nota pontuada (dura 1,5x).
struct Note {
  uint16_t freq;
  int8_t   div;
};

// Reproducao NAO bloqueante: chame update() a cada iteracao do loop().
class Audio {
public:
  void begin();
  void update(uint32_t nowMs);

  void startMusic(uint32_t nowMs);   // recomeca a musica do inicio
  void pauseMusic();                 // silencia e guarda a posicao
  void resumeMusic(uint32_t nowMs);  // continua da nota onde parou
  void stopMusic();

  void playEffect(AudioEffect effect, uint32_t nowMs);
  void setLevel(uint8_t level);      // musica acelera conforme o nivel

private:
  struct Player {
    const Note* notes       = nullptr;
    uint8_t     len         = 0;
    uint8_t     idx         = 0;
    uint32_t    noteStartMs = 0;
    uint32_t    noteDurMs   = 0;
    bool        active      = false;
    bool        loop        = false;
    bool        scaled      = false; // aplica aceleracao por nivel
  };

  Player   music_;
  Player   effect_;
  bool     musicPlaying_ = false;
  uint16_t speedPct_     = 100;
  uint16_t curFreq_      = 0xFFFF;

  uint32_t noteDuration(const Note& n, bool scaled) const;
  void     startNote(Player& p, uint32_t nowMs);
  bool     tick(Player& p, uint32_t nowMs);
  void     setTone(uint16_t freq);
};

#endif // AUDIO_H
