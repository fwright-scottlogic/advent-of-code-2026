#include <inttypes.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include "shared.h"

int main(void) {
  node_t nodes[LENGTH];
  for (uint16_t i = 0; i < LENGTH; i++) {
    nodes[i] = (node_t){i, 0, {0, 0, 0, 0}};
  }
  if (parse(nodes)) {
    return 1;
  }
  uint16_t numLights = 1;
  for (; numLights < LENGTH; numLights++) {
    if (nodes[numLights].degree == 0) {
      break;
    }
  }
  const uint8_t SIDE_LENGTH = (uint8_t)sqrt(numLights);
  uint16_t graph[GRAPH_WIDTH][GRAPH_WIDTH];
  uint16_t row = 0, column = 0;
  const uint16_t corner = findCorner(nodes);
  uint16_t next = corner;

  while (true) {
    if (column == 0) {
      if (row == 0) {
        next = findCorner(nodes);
        graph[row][column++] = next;
        continue;
      }
      next = findLeastNeighbour(
          nodes,
          graph[row - 1][0],
          row >= 1 ? graph[row - 1][1] : 0,
          row >= 2 ? graph[row - 2][0] : 0);
      graph[row][column++] = next;
    }
    next = row >= 1
      ? findNextNeighbour(nodes, next, graph[row - 1][column], graph[row - 1][column - 1])
      : findLeastNeighbour(nodes, next, column >= 2 ? graph[row][column - 2] : 0, 0);
    graph[row][column++] = next;
    
    if (column == SIDE_LENGTH) {
      column = 0;
      row++;
    }
    if (row == SIDE_LENGTH) {
      break;
    }
  }

  for (uint16_t i = 0; i < SIDE_LENGTH; i++) {
    for (uint16_t j = 0; j < SIDE_LENGTH; j++) {
      const uint16_t value = graph[i][j];
      switch (value) {
        case 1:
          fprintf(stdout, "ID 1: (%"PRIu16",%"PRIu16")->(47,30)\n", i, j);
          break;
        case 2:
          fprintf(stdout, "ID 2: (%"PRIu16",%"PRIu16")->(29,59)\n", i, j);
          break;
        case 3:
          fprintf(stdout, "ID 3: (%"PRIu16",%"PRIu16")->(56,35)\n", i, j);
          break;
        case 2026:
          fprintf(stdout, "ID 2026: (%"PRIu16",%"PRIu16")->(?,?)\n", i, j);
          break;
        default:
          break;
      }
    }
  }
  return 0;
}
