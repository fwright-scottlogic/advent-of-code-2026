#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include "constants.h"
#include "dependencies.h"
#include "positions.h"

#define X 23

typedef enum state_t {
  PARSING_DEPENDENT,
  PARSING_DEPENDENCE,
  PARSING_XPOSITION,
  PARSING_YPOSITION,
  PARSING_DEPENDENCY1,
  PARSING_DEPENDENCY2
} state_t;

int main(void) {
  dependency_t *dependencies = malloc(LENGTH * sizeof(dependency_t));
  initializeDependencies(dependencies);

  FILE* f = fopen("bin/input", "r");
  if (f == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.\n");
    return 1;
  }
  uint64_t number = 0;
  int64_t x = 0, y = 0;
  int8_t sign = 1;
  state_t state = PARSING_DEPENDENT;
  uint32_t dependent = 0;
  uint32_t dependency1 = 0, dependency2 = 0;
  dependence_t dependence = UNKNOWN;
  int c;
  while ((c = getc(f)) != EOF) {
    // overrides state
    if (c == '\n') {
      if (state == PARSING_YPOSITION) {
        y = sign * number;
      }
      appendInfo(dependencies,
        dependent,
        (info_t){dependence, (position_t){x, y}, dependency1, dependency2});
      switch (dependence) {
        case RELATIVE:
          appendInfo(dependencies,
            dependency1,
            (info_t){dependence, (position_t){-x, -y}, dependent, 0});
            break;
        case BETWEEN:
          appendInfo(dependencies,
            dependency1,
            (info_t){UP_SEQUENCE, (position_t){0, 0}, dependent, dependency2});
          appendInfo(dependencies,
            dependency2,
            (info_t){DOWN_SEQUENCE, (position_t){0, 0}, dependency1, dependent});
          break;
        default:
          break;
      }
      number = 0;
      dependent = 0;
      dependence = UNKNOWN;
      dependency1 = 0;
      dependency2 = 0;
      state = PARSING_DEPENDENT;
      sign = 1;
      continue;
    }
    switch (state) {
      case PARSING_DEPENDENT:
        if (c >= 'A' && c <= 'Z') {
          dependent = dependent * 26 + (char)c - 'A';
          break;
        }
        if (c == ' ') {
          state = PARSING_DEPENDENCE;
          break;
        }
        break;
      case PARSING_DEPENDENCE:
        switch (c) {
          case 'a':
            dependence = KNOWN;
            state = PARSING_XPOSITION;
            break;
          case 'b':
            dependence = BETWEEN;
            state = PARSING_DEPENDENCY1;
            break;
          case '+':
            dependence = RELATIVE;
            state = PARSING_XPOSITION;
            sign = +1;
            break;
          case '-':
            dependence = RELATIVE;
            state = PARSING_XPOSITION;
            sign = -1;
            break;
          default:
            break;
        }
        break;
      case PARSING_XPOSITION:
        if (c == '+') {
          sign = +1;
          break;
        }
        if (c == '-') {
          sign = -1;
          break;
        }
        if (c >= '0' && c <= '9') {
          number = number * 10 + c - '0';
          break;
        }
        if (c == ',') {
          x = sign * number;
          number = 0;
          state = PARSING_YPOSITION;
          break;
        }
        break;
      case PARSING_YPOSITION:
        if (c == '+') {
          sign = +1;
          break;
        }
        if (c == '-') {
          sign = -1;
          break;
        }
        if (c >= '0' && c <= '9') {
          number = number * 10 + c - '0';
          break;
        }
        if (c == ' ') {
          // should only happen when the state is relative
          y = sign * number;
          number = 0;
          state = PARSING_DEPENDENCY1;
        }
        break;
      case PARSING_DEPENDENCY1:
        if (c >= 'A' && c <= 'Z') {
          dependency1 = dependency1 * 26 + (char)c - 'A';
          break;
        }
        if (c == ' ' && dependency1 > 0) {
          state = PARSING_DEPENDENCY2;
          break;
        }
        break;
      case PARSING_DEPENDENCY2:
        if (c >= 'A' && c <= 'Z') {
          dependency2 = dependency2 * 26 + (char)c - 'A';
          break;
        }
        break;
      default:
        break;
    }
  }
  (void)fclose(f);
  const position_t X_POSITION = resolvePosition(dependencies, X);
  fprintf(stdout, "X is at (%"PRId64",%"PRId64")\n", X_POSITION.x, X_POSITION.y);
  free(dependencies);
  return 0;
}
