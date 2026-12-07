#include <inttypes.h>
#include <stdio.h>

#define LENGTH 27
#define SHOVEL (('A') + ((LENGTH) - (1)))

typedef enum state_t {
  PARSING_DEPENDENT,
  CHECKING_FOR_SHOVEL,
  PARSING_DEPENDENCE,
  PARSING_XPOSITION,
  PARSING_YPOSITION,
  PARSING_DEPENDENCY1,
  PARSING_DEPENDENCY2
} state_t;

typedef enum dependence_t {
  UNKNOWN,
  KNOWN,
  RELATIVE,
  BETWEEN
} dependence_t;

typedef struct position_t {
  int64_t x;
  int64_t y;
} position_t;

typedef struct dependency_t {
  dependence_t dependence;
  position_t position;
  char dependency1;
  char dependency2;
} dependency_t;

position_t addPositions(position_t augend, position_t addend) {
  return (position_t){augend.x + addend.x, augend.y + addend.y};
}

position_t avgPositions(position_t operand1, position_t operand2) {
  return (position_t){(operand1.x + operand2.x) / 2, (operand1.y + operand2.y) / 2};
}

dependency_t getDependency(dependency_t *dependencies, char majuscule) {
  return dependencies[majuscule - 'A'];
}

void setDependency(dependency_t *dependencies, char majuscule, dependency_t dependency) {
  dependencies[majuscule - 'A'] = dependency;
}

position_t resolvePosition(dependency_t *dependencies, char dependency) {
  const dependency_t DEPENDENCY = getDependency(dependencies, dependency);
  const position_t POSITION = DEPENDENCY.position;
  switch (DEPENDENCY.dependence) {
    case KNOWN:
      return POSITION;
    case RELATIVE:
      const position_t RECURSIVE_POSITION = resolvePosition(dependencies, DEPENDENCY.dependency1);
      return addPositions(POSITION, RECURSIVE_POSITION);
    case BETWEEN:
      const position_t RECURSIVE_POSITION1 = resolvePosition(dependencies, DEPENDENCY.dependency1);
      const position_t RECURSIVE_POSITION2 = resolvePosition(dependencies, DEPENDENCY.dependency2);
      return avgPositions(RECURSIVE_POSITION1, RECURSIVE_POSITION2);
    default:
      return (position_t){0,0};
  }
}

int main(void) {
  // 0--25 for A--Z, 26 reserved for the shovel
  dependency_t dependencies[LENGTH];
  for (uint8_t i = 0; i < LENGTH; i++) {
    dependencies[i] = (dependency_t){0, (position_t){0,0}, 0, 0};
  }

  FILE* f = fopen("bin/input", "r");
  if (f == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.\n");
    return 1;
  }
  uint64_t number = 0;
  int64_t x = 0, y = 0;
  int8_t sign = 1;
  state_t state = PARSING_DEPENDENT;
  char dependent = 0;
  char dependency1 = 0, dependency2 = 0;
  dependence_t dependence = UNKNOWN;
  int c;
  while ((c = getc(f)) != EOF) {
    // overrides state
    if (c == '\n') { 
      if (state == PARSING_YPOSITION) {
        y = sign * number;
      }
      setDependency(dependencies,
        dependent,
        (dependency_t){dependence, (position_t){x, y}, dependency1, dependency2});
      number = 0;
      state = PARSING_DEPENDENT;
      sign = 1;
    }
    switch (state) {
      case PARSING_DEPENDENT:
        if (c == 'S') {
          state = CHECKING_FOR_SHOVEL;
          break;
        }
        if (c >= 'A' && c <= 'Z') {
          dependent = (char)c;
          state = PARSING_DEPENDENCE;
        }
        break;
      case CHECKING_FOR_SHOVEL:
        if (c == 'H') {
          dependent = SHOVEL;
        }
        else {
          dependent = 'S';
        }
        state = PARSING_DEPENDENCE;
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
          dependency1 = (char)c;
          state = PARSING_DEPENDENCY2;
        }
        break;
      case PARSING_DEPENDENCY2:
        if (c >= 'A' && c <= 'Z') {
          dependency2 = (char)c;
        }
      default:
        break;
    }
  }
  (void)fclose(f);

  const position_t SHOVEL_POSITION = resolvePosition(dependencies, SHOVEL);
  fprintf(stdout, "Shovel is at (%"PRId64",%"PRId64")\n", SHOVEL_POSITION.x, SHOVEL_POSITION.y);
  
  return 0;
}