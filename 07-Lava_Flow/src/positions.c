#include "positions.h"

position_t addPositions(position_t augend, position_t addend) {
  return (position_t){augend.x + addend.x, augend.y + addend.y};
}

position_t subtractPositions(position_t minuend, position_t subtrahend) {
  return (position_t){minuend.x - subtrahend.x, minuend.y - subtrahend.y};
}

position_t avgPositions(position_t operand1, position_t operand2) {
  return (position_t){(operand1.x + operand2.x) / 2, (operand1.y + operand2.y) / 2};
}
