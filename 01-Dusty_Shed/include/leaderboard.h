#ifndef LEADERBOARD_H

#include <inttypes.h>
#include <stdio.h>

#include "constants.h"

typedef struct leaderboard {
  uint16_t first;
  uint16_t second;
  uint16_t third;
} leaderboard;

void outputLeaderboardResults(uint16_t* counter);

#endif
