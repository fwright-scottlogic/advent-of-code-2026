#ifndef POSITIONS_H
#define POSITIONS_H

#include "inttypes.h"

typedef struct position_t {
  int64_t x;
  int64_t y;
} position_t;

position_t addPositions(position_t augend, position_t addend);
position_t avgPositions(position_t operand1, position_t operand2);
position_t resolvePosition(dependency_t *dependencies, uint32_t dependency);

#endif