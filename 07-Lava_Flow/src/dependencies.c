#include "dependencies.h"

dependency_t getDependency(dependency_t *dependencies, uint32_t index) {
  return dependencies[index];
}

void appendInfo(dependency_t *dependencies, uint32_t index, info_t info) {
  dependencies[index].info[dependencies[index].index++] = info;
}

position_t resolvePosition(dependency_t *dependencies, uint32_t dependency) {
  const dependency_t DEPENDENCY = getDependency(dependencies, dependency);
  for (uint8_t i = 0; i < DEPENDENCY.index; i++) {
    const info_t INFO = DEPENDENCY.info[i];
    if (INFO.visited) {
      continue;
    }
    dependencies[dependency].info[i].visited = true;
    const position_t POSITION = INFO.position;
    position_t RECURSIVE_POSITION1, RECURSIVE_POSITION2;
    position_t result = {0, 0};
    switch (INFO.dependence) {
      case KNOWN:
        return POSITION;
      case RELATIVE:
        RECURSIVE_POSITION1 = resolvePosition(dependencies, INFO.dependency1);
        result = addPositions(POSITION, RECURSIVE_POSITION1);
        break;
      case BETWEEN:
        RECURSIVE_POSITION1 = resolvePosition(dependencies, INFO.dependency1);
        RECURSIVE_POSITION2 = resolvePosition(dependencies, INFO.dependency2);
        result = avgPositions(RECURSIVE_POSITION1, RECURSIVE_POSITION2);
        break;
      case UP_SEQUENCE:
        RECURSIVE_POSITION1 = resolvePosition(dependencies, INFO.dependency1);
        RECURSIVE_POSITION2 = resolvePosition(dependencies, INFO.dependency2);
        result = subtractPositions((position_t){2 * RECURSIVE_POSITION1.x, 2 * RECURSIVE_POSITION1.y}, RECURSIVE_POSITION2);
        break;
      case DOWN_SEQUENCE:
        RECURSIVE_POSITION1 = resolvePosition(dependencies, INFO.dependency1);
        RECURSIVE_POSITION2 = resolvePosition(dependencies, INFO.dependency2);
        result = subtractPositions(RECURSIVE_POSITION2,(position_t){2 * RECURSIVE_POSITION1.x, 2 * RECURSIVE_POSITION1.y});
        break;
      default:
        break;
    }
    if (result.x != 0 && result.y != 0) {
      return result;
    }
  }
  return (position_t){0,0};
}

void initializeDependencies(dependency_t *dependencies) {
  int32_t i;
  static info_t EMPTY = {UNKNOWN, {0, 0}, 0, 0, false};
  #pragma omp parallel for num_threads(14)
  for (i = 0; i < LENGTH; i++) {
    dependencies[i] = (dependency_t){{EMPTY, EMPTY, EMPTY, EMPTY, EMPTY}, 0};
  }
}
