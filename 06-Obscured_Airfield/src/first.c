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
  const uint8_t CENTER = (SIDE_LENGTH + 1) / 2 - 1;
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
    graph[row][column] = next;

    if (column++ == CENTER && row == CENTER) {
      break;
    }
    
    if (column == SIDE_LENGTH) {
      column = 0;
      row++;
    }
    if (row == SIDE_LENGTH) {
      break;
    }
  }
  fprintf(stdout, "Center light is light no. %"PRIu16"\n", graph[CENTER][CENTER]);
  return 0;
}
