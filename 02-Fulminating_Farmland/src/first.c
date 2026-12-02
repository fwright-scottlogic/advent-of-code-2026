#include <stdio.h>
#include <inttypes.h>
#include "shared.h"

int main(void) {
  FILE* input = fopen("./bin/input", "r");
  if (input == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.");
    return 1;
  }
  char waypoint = 'r';
  int step;
  uint32_t distance = 0;
  while ((step = getc(input)) != EOF) {
    distance += calcDistance(waypoint, (char)step);
    waypoint = (char)step;
  }
  fprintf(stdout, "Distance travelled by robot: %"PRIu32"\n", distance);
  (void)fclose(input);
  return 0;
}
