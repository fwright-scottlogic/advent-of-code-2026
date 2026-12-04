#include "process.h"

static uint32_t processString(String string) {
  if (string.length == 0) {
    return 0;
  }
  uint32_t i = 1;
  for (; i < string.length; i++) {
    bool isMatch = true;
    for (uint32_t j = 0; j < i; j++) {
      if (!isMatch) {
        break;
      }
      char c1 = '0';
      bool isConcrete = false;
      for (uint32_t k = j; k < string.length; k += i) {
        const char c2 = string.string[k];
        if (!isConcrete
          && c2 != '?') {
          c1 = c2;
          isConcrete = true;
          continue;
        }
        if (isConcrete
          && c2 != '?'
          && c1 != c2) {
            isMatch = false;
            break;
        }
      }
    }
    if (isMatch) {
      break;
    }
  }
  return i;
}

int parse(bool breakOnNewline) {
    FILE* input = fopen("./bin/input", "r");
  if (input == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.\n");
    return 1;
  }
  int r = 0, c;
  uint32_t instructions = 0;
  char string[LENGTH];
  uint32_t index = 0;
  while ((c = getc(input))) {
    switch (c) {
      case '\n':
        if (breakOnNewline) {
          instructions += processString((String){string, index});
          index = 0;
        }
        break;
      case EOF:
        instructions += processString((String){string, index});
        index = 0;
        goto break_loop;
      case 'r':
      case 'o':
      case 'y':
      case 'g':
      case 'b':
      case 'v':
      case '?':
        string[index++] = (char)c;
        break;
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
