#include <stdbool.h>
#include <stdio.h>
#include <inttypes.h>
#include "shared.h"

typedef struct counter_t {
  uint16_t r;
  uint16_t o;
  uint16_t y;  
  uint16_t g;  
  uint16_t b;  
  uint16_t v;
} counter_t;

counter_t editCounter(counter_t counter, char colour, int16_t addend) {
  switch (colour) {
      case 'r':
        counter.r += addend;
        break;
      case 'o':
        counter.o += addend;
        break;
      case 'y':
        counter.y += addend;
        break;
      case 'g':
        counter.g += addend;
        break;
      case 'b':
        counter.b += addend;
        break;
      case 'v':
        counter.v += addend;
      default:
        break;
    }
  return counter;
}

uint16_t calc(counter_t counter) {
  char waypoint = 'r';
  uint16_t distance = 0;
  while (true) {
    const counter_t distances = {
      counter.r != 0 ? calcDistance(waypoint, 'r') : 0,
      counter.o != 0 ? calcDistance(waypoint, 'o') : 0,
      counter.y != 0 ? calcDistance(waypoint, 'y') : 0,
      counter.g != 0 ? calcDistance(waypoint, 'g') : 0,
      counter.b != 0 ? calcDistance(waypoint, 'b') : 0,
      counter.v != 0 ? calcDistance(waypoint, 'v') : 0
    };
    uint16_t distanceMax = 0;
    if (distances.r > distanceMax) {
      distanceMax = distances.r;
      waypoint = 'r';
    }
    if (distances.o > distanceMax) {
      distanceMax = distances.o;
      waypoint = 'o';
    }
    if (distances.y > distanceMax) {
      distanceMax = distances.y;
      waypoint = 'y';
    }
    if (distances.g > distanceMax) {
      distanceMax = distances.g;
      waypoint = 'g';
    }
    if (distances.b > distanceMax) {
      distanceMax = distances.b;
      waypoint = 'b';
    }
    if (distances.v > distanceMax) {
      distanceMax = distances.v;
      waypoint = 'v';
    }
    if (distanceMax == 0) {
      break;
    }
    distance += distanceMax;
    counter = editCounter(counter, waypoint, -1);
  }
  return distance;
}

int main(void) {
  FILE* input = fopen("./bin/input", "r");
  if (input == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.");
    return 1;
  }
  counter_t counter = {0, 0, 0, 0, 0, 0};
  {
    int step;
    while ((step = getc(input)) != EOF) {
      counter = editCounter(counter, (char)step, +1);
    }
  }
  uint16_t totalDistance = calc(counter);
  (void)fprintf(stdout, "Distance travelled by robot: %"PRId16"\n", totalDistance);
  (void)fclose(input);
  return 0;
}
