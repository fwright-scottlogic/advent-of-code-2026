#include <inttypes.h>
#include <stdio.h>

typedef struct node_t {
  uint64_t value;
  uint8_t neighbours;
  uint64_t* neighbourhood;
} node_t;

node_t appendNeighbour(node_t node, uint64_t neighbour) {
  const uint8_t neighbours = node.neighbours;
  uint64_t *neighbourhood = node.neighbourhood;
  switch (neighbours) {
    case 3:
      if (neighbourhood[2] == neighbour) {return node;}
    case 2:
      if (neighbourhood[1] == neighbour) {return node;}
    case 1:
      if (neighbourhood[0] == neighbour) {return node;}
    case 0:
      node.neighbourhood[node.neighbours++] = neighbour;
    case 4:
    default:
      return node;
  }
}

void processLights(node_t *nodes, uint64_t primary, uint64_t *secondary) {
  nodes[primary] = appendNeighbour(nodes[primary], *secondary);
  nodes[*secondary] = appendNeighbour(nodes[*secondary], primary);
  *secondary = 0;
}

int main(void) {
  FILE* f = fopen("bin/input", "r");
  int c;
  uint64_t primary = 0;
  uint64_t number = 0;
  node_t nodes[10];
  for (uint8_t i = 1; i < 10; i++) {
    uint64_t neighbourhood[4];
    nodes[i] = (node_t){i, 0, neighbourhood};
  }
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
  for (uint8_t i = 1; i < 10; i++) {
    const node_t node = nodes[i];
    fprintf(stdout, "Light no. %"PRIu64" is connected to %"PRIu8" other lights.\n", node.value, node.neighbours);
  }
  fclose(f);
  return 0;
}