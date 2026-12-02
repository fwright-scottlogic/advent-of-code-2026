#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <inttypes.h>
#include <stdio.h>

#include "constants.h"

typedef struct leaderboard {
  uint16_t first : 11;
  uint16_t second : 11;
  uint16_t third : 10;
} leaderboard;

void outputLeaderboardResults(uint16_t* counter);

#endif
