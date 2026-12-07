#include "dependencies.h"

dependency_t getDependency(dependency_t *dependencies, uint32_t index) {
  return dependencies[index];
}

void setDependency(dependency_t *dependencies, uint32_t index, dependency_t dependency) {
  dependencies[index] = dependency;
}

position_t resolvePosition(dependency_t *dependencies, uint32_t dependency) {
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
