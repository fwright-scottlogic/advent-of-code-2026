#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

#define LENGTH 20

typedef struct Lengths {
  uint16_t r;
  uint16_t o;
  uint16_t y;
  uint16_t g;
  uint16_t b;
  uint16_t v;
  uint16_t _;
} Lengths;

typedef struct String {
  char *string;
  uint16_t length;
} String;

String append(String string, char c) {
  string.string[string.length++] = c;
  return string;
}

bool matches(String string, String pattern) {
  uint16_t j = 0;
  if (pattern.length == 0) {
    return false;
  }
  for (uint16_t i = 0; i < string.length; i++) {
    const char current = string.string[i];
    if (current != '?'
      && current != pattern.string[j]) {
      return false;
    }
    if (++j == pattern.length) {
      j = 0;
    }
  }
  return true;
}

uint16_t processString(String string, String pattern, uint16_t index) {
  if (matches(string, pattern)) {
    return pattern.length;
  }
  if (index == string.length) {
    // Pattern doesn't match.
    return string.length;
  }
  const char c = string.string[index];
  switch (c) {
    case 'r':
    case 'o':
    case 'y':
    case 'g':
    case 'b':
    case 'v':
      pattern = append(pattern, c);
      break;
    case '?':
      const Lengths lengths = {
        processString(string, append(pattern, 'r'), index + 1),
        processString(string, append(pattern, 'o'), index + 1),
        processString(string, append(pattern, 'y'), index + 1),
        processString(string, append(pattern, 'g'), index + 1),
        processString(string, append(pattern, 'b'), index + 1),
        processString(string, append(pattern, 'v'), index + 1),
        processString(string, pattern, index + 1)
      };
      uint16_t min = 1000;
      if (lengths.r < min) {
        pattern = append(pattern, 'r');
        min = lengths.r;
      }
      if (lengths.o < min) {
        pattern = append(pattern, 'o');
        min = lengths.o;
      }
      if (lengths.y < min) {
        pattern = append(pattern, 'y');
        min = lengths.y;
      }
      if (lengths.g < min) {
        pattern = append(pattern, 'g');
        min = lengths.g;
      }
      if (lengths.b < min) {
        pattern = append(pattern, 'b');
        min = lengths.b;
      }
      if (lengths.v < min) {
        pattern = append(pattern, 'v');
        min = lengths.v;
      }
      if (lengths._ < min) {
        min = lengths._;
      }
      return min;
    default:
      (void)fprintf(stderr, "Parse error: got %c; returning 0 from processString()\n", c);
      return 0;
  }
  return processString(string, pattern, index + 1);
}

int main(void) {
  FILE* input = fopen("./bin/input", "r");
  if (input == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.");
    return 1;
  }
  int r = 0, c;
  uint16_t instructions = 0;
  char string[LENGTH];
  char pattern[LENGTH];
  uint16_t index = 0;
  while ((c = getc(input))) {
    switch (c) {
      case '\n':
        instructions += processString((String){string, index}, (String){pattern, 0}, 0);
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
        instructions += processString((String){string, index}, (String){pattern, 0}, 0);
        index = 0;
        goto break_loop;
      default:
        (void)fprintf(stderr, "Parse error: got %c\n", c);
        r = 1;
        goto early_return;
    }
  }
break_loop:
(void)fprintf(stdout, "Minimum required number of instructions: %"PRIu16"\n", instructions);
early_return:
  (void)fclose(input);
  return r;
}
