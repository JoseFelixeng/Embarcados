#ifndef TETROMINOES_H
#define TETROMINOES_H

#include <stdint.h>

enum TetrominoType : uint8_t {
  PIECE_I = 0,
  PIECE_O = 1,
  PIECE_T = 2,
  PIECE_S = 3,
  PIECE_Z = 4,
  PIECE_J = 5,
  PIECE_L = 6,
  PIECE_COUNT = 7
};

// Cada peca possui 4 rotacoes representadas em uma matriz 4x4 (bit 15 = [0,0], bit 0 = [3,3])
constexpr uint16_t TETROMINO_SHAPES[PIECE_COUNT][4] = {
  // I
  { 0x0F00, 0x2222, 0x00F0, 0x4444 },
  // O
  { 0x6600, 0x6600, 0x6600, 0x6600 },
  // T
  { 0x4E00, 0x4640, 0x0E40, 0x4C40 },
  // S
  { 0x6C00, 0x4620, 0x06C0, 0x8C40 },
  // Z
  { 0xC600, 0x2640, 0x0C60, 0x4C80 },
  // J
  { 0x8E00, 0x6440, 0x0E20, 0x44C0 },
  // L
  { 0x2E00, 0x4460, 0x0E80, 0xC440 }
};

inline uint16_t getTetrominoMask(uint8_t type, uint8_t rotation) {
  return TETROMINO_SHAPES[type % PIECE_COUNT][rotation & 0x03];
}

inline bool isTetrominoCell(uint16_t mask, uint8_t localRow, uint8_t localCol) {
  return (mask & (static_cast<uint16_t>(0x8000U) >> (localRow * 4 + localCol))) != 0;
}

#endif // TETROMINOES_H
