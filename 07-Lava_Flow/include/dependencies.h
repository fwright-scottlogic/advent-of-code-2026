#ifndef DEPENDENCIES_H
#define DEPENDENCIES_H

#include "positions.h"

typedef enum dependence_t {
  UNKNOWN,
  KNOWN,
  RELATIVE,
  BETWEEN
} dependence_t;

typedef struct dependency_t {
  dependence_t dependence;
  position_t position;
  uint32_t dependency1;
  uint32_t dependency2;
} dependency_t;

dependency_t getDependency(dependency_t *dependencies, uint32_t index);
void setDependency(dependency_t *dependencies, uint32_t index, dependency_t dependency);
position_t resolvePosition(dependency_t *dependencies, uint32_t dependency);

#endif
