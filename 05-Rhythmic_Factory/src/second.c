#include <inttypes.h>
#include <stdio.h>
#include "shared.h"

uint64_t applyFunctions(function_t *functions,
  uint8_t functionIndex,
  uint8_t functionCount,
  counter_t *counters,
  uint32_t *counterIndex,
  counter_t current) {
  const uint64_t NUMBER = current.number;
  if (NUMBER > 9999) {
    return 0;
  }
  const bool IS_PRESENT = isPresent(counters, *counterIndex, NUMBER);
  uint64_t sum = 0;
  if (!IS_PRESENT) {
    counters[(*counterIndex)++] = current;
    sum += current.number;
  }
  if (functionIndex == functionCount) {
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
  if (RESULT == NUMBER || isPresent(counters, *counterIndex, RESULT)) {
    return sum;
  }
  const counter_t NEW = (counter_t){RESULT, 0};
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
