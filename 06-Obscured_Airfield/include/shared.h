#ifndef SHARED_H
#define SHARED_H

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

#define LENGTH 2116
#define GRAPH_WIDTH 46

typedef struct node_t {
  uint16_t value;
  uint8_t degree;
  uint16_t neighbourhood[4];
} node_t;

uint16_t findCorner(node_t *nodes);
uint16_t findLeastNeighbour(node_t *nodes, uint16_t operand, uint16_t exclude1, uint16_t exclude2);
uint16_t findNextNeighbour(node_t *nodes, uint16_t operand, uint16_t include, uint16_t exclude);
int parse(node_t *nodes);

#endif
