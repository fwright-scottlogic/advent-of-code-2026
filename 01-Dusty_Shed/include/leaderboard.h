#ifndef LEADERBOARD_H

#include <inttypes.h>
#include <stdio.h>

#include "constants.h"

typedef struct leaderboard {
  uint16_t first : 10;
  uint16_t second : 10;
  uint16_t third : 10;
  uint8_t padding : 2;
} leaderboard;

void outputLeaderboardResults(uint16_t* counter);

#endif
