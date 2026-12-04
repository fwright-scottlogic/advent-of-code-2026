#include "shared.h"

static uint8_t rank(char colour) {
  switch (colour) {
    case 'r':
      return 0;
    case 'o':
      return 1;
    case 'y':
      return 2;
    case 'g':
      return 3;
    case 'b':
      return 4;
    default: // case 'v':
      return 5;
  }
}

uint8_t calcDistance(char waypoint, char step) {
  const uint8_t WAYPOINT_RANK = rank(waypoint);
  const uint8_t STEP_RANK = rank(step);
  return (WAYPOINT_RANK >= STEP_RANK) ? 6 + STEP_RANK - WAYPOINT_RANK : STEP_RANK - WAYPOINT_RANK;
}
