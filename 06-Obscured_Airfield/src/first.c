#include <inttypes.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>

#define LENGTH 10000
#define GRAPH_WIDTH 100

typedef struct node_t {
  uint64_t value;
  uint8_t degree;
  /*
    The below causes a "differs in levels of indirection" warning
    in MSVC (no. C4047). Ignore it.
  */
  uint64_t neighbourhood[4];
} node_t;

node_t appendNeighbour(node_t node, uint64_t neighbour) {
  const uint8_t degree = node.degree;
  uint64_t *neighbourhood = node.neighbourhood;
  switch (degree) {
    case 3:
      if (neighbourhood[2] == neighbour) {return node;}
    case 2:
      if (neighbourhood[1] == neighbour) {return node;}
    case 1:
      if (neighbourhood[0] == neighbour) {return node;}
    case 0:
      node.neighbourhood[node.degree++] = neighbour;
    case 4:
    default:
      return node;
  }
}

void processLights(node_t *nodes, uint64_t primary, uint64_t *number) {
  nodes[primary] = appendNeighbour(nodes[primary], *number);
  nodes[*number] = appendNeighbour(nodes[*number], primary);
  *number = 0;
}

uint64_t findCorner(node_t *nodes) {
  node_t node;
  // find the first corner light
  for (uint64_t i = 1; i < LENGTH; i++) {
    node = nodes[i];
    if (node.degree == 2) {
      return i;
    }
  }
  return 0; // here for completenes; will never happen
}

uint64_t findLeastNeighbour(node_t *nodes, uint64_t operand, uint64_t exclude1, uint64_t exclude2) {
  node_t primary = nodes[operand];
  uint64_t *neighbourhood = primary.neighbourhood;
  int64_t neighbour = 0;
  for (uint8_t i = 0; i < primary.degree; i++) {
    neighbour = neighbourhood[i];
    const node_t node = nodes[neighbour];
    if (operand == node.value
    || node.value == exclude1
    || node.value == exclude2) {continue;}
    switch (node.degree) {
      case 2:
      case 3:
        return neighbour;
      default:
        break;
    }
  }
  return neighbour;
}

bool isNeighbour(node_t operand, uint64_t prospective) {
  uint64_t *neighbourhood = operand.neighbourhood;
  for (uint8_t i = 0; i < operand.degree; i++) {
    const uint64_t ACTUAL = neighbourhood[i];
    if (prospective == ACTUAL) {
      return true;
    }
  }
  return false;
}

uint64_t findNextNeighbour(node_t *nodes, uint64_t operand, uint64_t include, uint64_t exclude) {
  node_t primary = nodes[operand];
  uint64_t *neighbourhood = primary.neighbourhood;
  uint64_t neighbour = 0;
  for (uint8_t i = 0; i < primary.degree; i++) {
    neighbour = neighbourhood[i];
    if (neighbour == exclude) {continue;}
    const node_t node = nodes[neighbour];
    if (isNeighbour(node, include)) {
      return neighbour;
    }
  }
  return 0;
}

int main(void) {
  FILE* f = fopen("bin/input", "r");
  if (f == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.\n");
    return 1;
  }
  int c;
  uint64_t primary = 0;
  uint64_t number = 0;
  node_t nodes[LENGTH];
  for (uint16_t i = 1; i < LENGTH; i++) {
    uint64_t neighbourhood[4];
    nodes[i] = (node_t){i, 0, neighbourhood};
  }

  bool run = true;
  while (run) {
    c = getc(f);
    switch (c) {
      case '-':
        primary = number;
        number = 0;
        break;
      case EOF:
        run = false;
      case '\n':
        processLights(nodes, primary, &number);
        primary = 0;
        break;
      case ',':
        processLights(nodes, primary, &number);
        break;
      default:
        number = number * 10 + (char)c - '0';
    }
  }
  fclose(f);
  uint32_t numLights = 1;
  for (; numLights < LENGTH; numLights++) {
    if (nodes[numLights].degree == 0) {
      break;
    }
  }
  const uint16_t SIDE_LENGTH = (uint8_t)sqrt(numLights);
  const uint16_t CENTER = (SIDE_LENGTH + 1) / 2 - 1;
  uint64_t graph[GRAPH_WIDTH][GRAPH_WIDTH];
  uint16_t row = 0, column = 1;
  const uint64_t corner = findCorner(nodes);
  uint64_t next = corner;

  // work out top row
  graph[0][0] = corner;
  while (true) {
    next = findLeastNeighbour(nodes, next, column >= 2 ? graph[row][column - 2] : 0, 0);
    graph[row][column++] = next;
    if (column == SIDE_LENGTH) {
      column = 0;
      row++;
      break;
    }
  }

  // work out subsequent rows
  while (true) {
    if (column == 0) {
      next = findLeastNeighbour(
          nodes,
          graph[row - 1][0],
          row >= 1 ? graph[row - 1][1] : 0,
          row >= 2 ? graph[row - 2][0] : 0);
      graph[row][column++] = next;
    }
    next = findNextNeighbour(
      nodes,
      next,
      graph[row - 1][column],
      graph[row - 1][column - 1]
    );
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
  fprintf(stdout, "Center light is light no. %"PRIu64"\n", graph[CENTER][CENTER]);
  return 0;
}