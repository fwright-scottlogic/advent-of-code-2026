#ifndef DEPENDENCIES_H
#define DEPENDENCIES_H

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include "constants.h"
#include "positions.h"

typedef enum dependence_t {
  UNKNOWN,
  KNOWN,
  RELATIVE,
  BETWEEN,
  UP_SEQUENCE,
  DOWN_SEQUENCE
} dependence_t;

typedef struct info_t {
  dependence_t dependence;
  position_t position;
  uint32_t dependency1;
  uint32_t dependency2;
  bool visited;
} info_t;

typedef struct dependency_t {
  info_t info[5];
  uint8_t index;
} dependency_t;

dependency_t getDependency(dependency_t *dependencies, uint32_t index);
void appendInfo(dependency_t *dependencies, uint32_t index, info_t info);
position_t resolvePosition(dependency_t *dependencies, uint32_t dependency);
void initializeDependencies(dependency_t *dependencies);

#endif
