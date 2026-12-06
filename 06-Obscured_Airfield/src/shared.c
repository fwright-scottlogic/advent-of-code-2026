#include "shared.h"

static node_t appendNeighbour(node_t node, uint16_t neighbour) {
  const uint8_t degree = node.degree;
  uint16_t *neighbourhood = node.neighbourhood;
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

static void processLights(node_t *nodes, uint16_t primary, uint16_t *number) {
  if (primary == 0
    || primary > LENGTH
    || *number == 0
    || *number > LENGTH) {
    return;
  }
  nodes[primary] = appendNeighbour(nodes[primary], *number);
  nodes[*number] = appendNeighbour(nodes[*number], primary);
  *number = 0;
}

uint16_t findCorner(node_t *nodes) {
  node_t node;
  // find the first corner light
  for (uint16_t i = 1; i < LENGTH; i++) {
    node = nodes[i];
    if (node.degree == 2) {
      return i;
    }
  }
  return 0; // here for completenes; will never happen
}

uint16_t findLeastNeighbour(node_t *nodes, uint16_t operand, uint16_t exclude1, uint16_t exclude2) {
  node_t primary = nodes[operand];
  uint16_t *neighbourhood = primary.neighbourhood;
  uint16_t neighbour = 0;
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

bool isNeighbour(node_t operand, uint16_t prospective) {
  uint16_t *neighbourhood = operand.neighbourhood;
  for (uint8_t i = 0; i < operand.degree; i++) {
    const uint16_t ACTUAL = neighbourhood[i];
    if (prospective == ACTUAL) {
      return true;
    }
  }
  return false;
}

uint16_t findNextNeighbour(node_t *nodes, uint16_t operand, uint16_t include, uint16_t exclude) {
  node_t primary = nodes[operand];
  uint16_t *neighbourhood = primary.neighbourhood;
  uint16_t neighbour = 0;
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

int parse(node_t *nodes) {
  FILE* f = fopen("bin/input", "r");
  if (f == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.\n");
    return 1;
  }  
  int c;
  uint16_t primary = 0;
  uint16_t number = 0;
  while ((c = getc(f)) != EOF) {
    switch (c) {
      case '-':
        primary = number;
        number = 0;
        break;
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
  (void)fclose(f);
  return 0;
}
