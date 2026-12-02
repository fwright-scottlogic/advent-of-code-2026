#include <stdbool.h>
#include <stdio.h>
#include <inttypes.h>
#include "shared.h"

typedef struct counter_t {
  int16_t r;
  int16_t o;
  int16_t y;  
  int16_t g;  
  int16_t b;  
  int16_t v;
} counter_t;

int16_t calc(counter_t counter) {
  char waypoint = 'r';
  int16_t distance = 0;
  while (true) {
    const int16_t distanceR = counter.r != 0 ? calcDistance(waypoint, 'r') : 0;
    const int16_t distanceO = counter.o != 0 ? calcDistance(waypoint, 'o') : 0;
    const int16_t distanceY = counter.y != 0 ? calcDistance(waypoint, 'y') : 0;
    const int16_t distanceG = counter.g != 0 ? calcDistance(waypoint, 'g') : 0;
    const int16_t distanceB = counter.b != 0 ? calcDistance(waypoint, 'b') : 0;
    const int16_t distanceV = counter.v != 0 ? calcDistance(waypoint, 'v') : 0;
    int16_t distanceMax = 0;
    if (distanceR > distanceMax) {
      distanceMax = distanceR;
      waypoint = 'r';
    }
    if (distanceO > distanceMax) {
      distanceMax = distanceO;
      waypoint = 'o';
    }
    if (distanceY > distanceMax) {
      distanceMax = distanceY;
      waypoint = 'y';
    }
    if (distanceG > distanceMax) {
      distanceMax = distanceG;
      waypoint = 'g';
    }
    if (distanceB > distanceMax) {
      distanceMax = distanceB;
      waypoint = 'b';
    }
    if (distanceV > distanceMax) {
      distanceMax = distanceV;
      waypoint = 'v';
    }
    if (distanceMax == 0) {
      break;
    }
    distance += distanceMax;
    switch (waypoint) {
      case 'r':
        counter.r--;
        break;
      case 'o':
        counter.o--;
        break;
      case 'y':
        counter.y--;
        break;
      case 'g':
        counter.g--;
        break;
      case 'b':
        counter.b--;
        break;
      default:
        counter.v--;
        break;
    }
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
      switch (step) {
        case 'r':
          counter.r++;
          break;
        case 'o':
          counter.o++;
          break;
        case 'y':
          counter.y++;
          break;
        case 'g':
          counter.g++;
          break;
        case 'b':
          counter.b++;
          break;
        case 'v':
          counter.v++;
        default:
          break;
      }
    }
  }
  int16_t totalDistance = calc(counter);
  (void)fprintf(stdout, "Distance travelled by robot: %"PRId16"\n", totalDistance);
  (void)fclose(input);
  return 0;
}
