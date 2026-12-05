#include "shared.h"

static uint64_t append(uint64_t prefix, uint64_t suffix, uint64_t foobar) {
  UNUSED(foobar);
  return prefix * 10 + suffix;
}

static uint64_t multiply(uint64_t multiplier, uint64_t multiplicand, uint64_t foobar) {
  UNUSED(foobar);
  return multiplier * multiplicand;
}

static uint64_t divide(uint64_t dividend, uint64_t divisor, uint64_t foobar) {
  UNUSED(foobar);
  return dividend / divisor;
}

static uint64_t replace(uint64_t operand, uint64_t digit, uint64_t replacement) {
  if (operand == 0 && digit == 0) {
    return replacement;
  }
  uint8_t string[STR_LENGTH];
  uint8_t index = 0;
  while (operand > 0) {
    const uint8_t UNIT = operand % 10;
    string[index++] = (uint8_t)(UNIT == digit ? replacement : UNIT);
    operand /= 10;
  }
  uint64_t result = 0;
  for (int8_t i = index - 1; i >= 0; i--) {
    result = result * 10 + string[i];
  }
  return result;
}

static uint64_t octal(uint64_t operand, uint64_t foo, uint64_t bar) {
  UNUSED(foo);
  UNUSED(bar);
  uint8_t string[STR_LENGTH];
  uint8_t index = 0;
  while (operand > 0) {
    string[index++] = operand % 8;
    operand /= 8;
  }
  uint64_t result = 0;
  for (int8_t i = index - 1; i >= 0; i--) {
    result = result * 10 + string[i];
  }
  return result;
}

static uint64_t backspace(uint64_t string, uint64_t foo, uint64_t bar) {
  UNUSED(foo);
  UNUSED(bar);
  return string / 10;
}

bool isPresent(counter_t *counters, uint32_t index, uint64_t operand) {
  for (uint32_t i = 0; i < index; i++) {
    const counter_t counter = counters[i];
    if (operand == counter.number) {
      return true;
    }
  }
  return false;
}

function_t processCommand(char *command, uint8_t length) {
  uint64_t(*button)(uint64_t, uint64_t, uint64_t);
  uint64_t param1 = DUMMY, param2 = DUMMY;
  switch (command[0]) {
    case '*':
      param1 = command[1] - '0';
      button = &multiply;
      break;
    case '/':
      param1 = command[1] - '0';
      button = &divide;
      break;
    case 'o':
      button = &octal;
      break;
    case 'b':
      button = &backspace;
      break;
    default:
      if (length == 1) {
        param1 = command[0] - '0';
        button = &append;
        break;
      }
      param1 = command[0] - '0';
      param2 = command[3] - '0';
      button = &replace;
      break;
  }
  return (function_t){button, param1, param2};
}
