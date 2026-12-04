#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

#define LENGTH 20

bool matches(char *string, char *pattern, uint8_t stringLength, uint8_t patternLength) {
  uint8_t j = 0;
  for (uint8_t i = 0; i < stringLength; i++) {
    const char current = string[i];
    if (current != '?'
      && current != pattern[j]) {
      return false;
    }
    if (++j == patternLength) {
      j = 0;
    }
  }
  return true;
}

uint32_t processString(char* string, uint8_t stringLength) {
  char pattern[LENGTH];
  uint8_t index = 0;
  for (uint8_t i = 0; i < stringLength; i++) {
    const char c = string[i];
    switch (c) {
      case 'r':
      case 'o':
      case 'y':
      case 'g':
      case 'b':
      case 'v':
        pattern[index++] = c;
        if (matches(string, pattern, stringLength, index)) {
          return index;
        }
        break;
      case '?':
        break;
      default:
        (void)fprintf(stderr, "Parse error: got %c\n; returning 0 from processString()", c);
    }
  }
  return 0;
}

int main(void) {
  FILE* input = fopen("./bin/input", "r");
  if (input == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.");
    return 1;
  }
  int r = 0, c;
  uint32_t instructions = 0;
  char string[LENGTH];
  uint8_t index = 0;
  while ((c = getc(input))) {
    switch (c) {
      case '\n':
        instructions += processString(string, index);
        index = 0;
        break;
      case 'r':
      case 'o':
      case 'y':
      case 'g':
      case 'b':
      case 'v':
      case '?':
        string[index++] = (char)c;
        break;
      case EOF:
        goto break_loop;
      default:
        (void)fprintf(stderr, "Parse error: got %c\n", c);
        r = 1;
        goto early_return;
    }
  }
break_loop:
(void)fprintf(stdout, "Minimum required number of instructions: %"PRIu32"\n", instructions);
early_return:
  (void)fclose(input);
  return r;
}
