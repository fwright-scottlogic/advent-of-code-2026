#include <assert.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

// ******************************************************************************

// Source - https://stackoverflow.com/a/3599170
// Posted by mtvec, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-05, License - CC BY-SA 3.0

#define UNUSED(x) (void)(x)

// ******************************************************************************

#define LENGTH 100000
#define STR_LENGTH 20
#define DUMMY 0

typedef struct counter_t {
  uint64_t number;
  uint8_t operations;
} counter_t;

typedef struct function_t {
  uint64_t (*apply)(uint64_t, uint64_t, uint64_t);
  uint64_t param1;
  uint64_t param2;
} function_t;

uint64_t append(uint64_t prefix, uint64_t suffix, uint64_t foobar) {
  UNUSED(foobar);
  return prefix * 10 + suffix;
}

uint64_t multiply(uint64_t multiplier, uint64_t multiplicand, uint64_t foobar) {
  UNUSED(foobar);
  return multiplier * multiplicand;
}

uint64_t divide(uint64_t dividend, uint64_t divisor, uint64_t foobar) {
  UNUSED(foobar);
  return dividend / divisor;
}

uint64_t replace(uint64_t operand, uint64_t digit, uint64_t replacement) {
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

uint64_t octal(uint64_t operand, uint64_t foo, uint64_t bar) {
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

uint64_t backspace(uint64_t string, uint64_t foo, uint64_t bar) {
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

uint64_t applyFunctions(function_t *functions,
  uint8_t functionIndex,
  uint8_t functionCount,
  counter_t *counters,
  uint32_t *counterIndex,
  counter_t current) {
  const uint64_t NUMBER = current.number;
  const bool IS_PRESENT = isPresent(counters, *counterIndex, NUMBER);
  uint64_t sum = 0;
  if (!IS_PRESENT) {
    counters[(*counterIndex)++] = current;
    sum += current.number;
  }
  const uint8_t OPERATIONS = current.operations;
  if (functionIndex == functionCount
  || OPERATIONS == 3) {
    return IS_PRESENT ? 0 : current.number;
  }
  // try without current function:
  sum += applyFunctions(functions,
    functionIndex + 1,
    functionCount,
    counters,
    counterIndex,
    current);

  // try with current function:
  const function_t FUNCTION = functions[functionIndex];
  uint64_t(*f)(uint64_t, uint64_t, uint64_t) = FUNCTION.apply;
  const uint64_t PARAM1 = FUNCTION.param1;
  const uint64_t PARAM2 = FUNCTION.param2;
  const uint64_t RESULT = f(NUMBER, PARAM1, PARAM2);
  // if (RESULT == NUMBER) {
  //   return sum;
  // }
  const counter_t NEW = (counter_t){RESULT, OPERATIONS + 1};
  sum += applyFunctions(functions,
    0,
    functionCount,
    counters,
    counterIndex,
    NEW);
  return sum;
}

int main(void) {
  FILE* f = fopen("./bin/input", "r");
  if (f == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.\n");
    return 1;
  }
  int c;
  char command[4];
  uint8_t commandIndex = 0;
  bool isParsing = false;
  function_t functions[STR_LENGTH];
  uint8_t functionIndex = 0;
  while ((c = getc(f)) != EOF) {
    switch (c) {
      case '[':
        commandIndex = 0;
        isParsing = true;
        break;
      case ']':
        functions[functionIndex++] = processCommand(command, commandIndex);
        commandIndex = 0;
        isParsing = false;
        break;
      default:
        if (!isParsing) {continue;}
        command[commandIndex++] = (char)c;
        break;
    }
  }
  counter_t counters[LENGTH];
  counters[0] = (counter_t){0,0};
  uint32_t counterIndex = 1;
  const uint64_t RESULT = applyFunctions(functions,
    0,
    functionIndex,
    counters,
    &counterIndex,
    (counter_t){0, 0});
  (void)fprintf(stdout, "Sum of combinations: %"PRIu64"\n", RESULT);
  (void)fclose(f);
	return 0;
}
