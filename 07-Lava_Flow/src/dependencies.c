#include "dependencies.h"

dependency_t getDependency(dependency_t *dependencies, uint32_t index) {
  return dependencies[index];
}

void appendInfo(dependency_t *dependencies, uint32_t index, info_t info) {
  dependencies[index].info[dependencies[index].index++] = info;
}

position_t resolvePosition(dependency_t *dependencies, uint32_t dependency) {
  const dependency_t DEPENDENCY = getDependency(dependencies, dependency);
  if (DEPENDENCY.visited) {
    return (position_t){0,0};
  }
  dependencies[dependency].visited = true;
  for (uint8_t i = 0; i < DEPENDENCY.index; i++) {
    const info_t INFO = DEPENDENCY.info[i];
    const position_t POSITION = INFO.position;
    position_t RECURSIVE_POSITION1, RECURSIVE_POSITION2, DIFFERENCE;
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
      case SEQUENCE:
        RECURSIVE_POSITION1 = resolvePosition(dependencies, INFO.dependency1);
        RECURSIVE_POSITION2 = resolvePosition(dependencies, INFO.dependency2);
        DIFFERENCE = subtractPositions(RECURSIVE_POSITION1, RECURSIVE_POSITION2);
        result = addPositions(RECURSIVE_POSITION1, DIFFERENCE);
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
  static info_t EMPTY = {UNKNOWN, {0, 0}, 0, 0};
  #pragma omp parallel for num_threads(14)
  for (i = 0; i < LENGTH; i++) {
    dependencies[i] = (dependency_t){{EMPTY, EMPTY, EMPTY, EMPTY, EMPTY}, 0, false};
  }
}
