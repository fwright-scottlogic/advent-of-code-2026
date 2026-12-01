#include "leaderboard.h"

static leaderboard judgeMostFrequent(uint16_t* counter, leaderboard most, uint16_t item, uint16_t count) {
  if (most.first == 0 || count > counter[most.first]) {
    return (leaderboard){item, most.first, most.second};
  }
  if (most.second == 0 || count > counter[most.second]) {
    return (leaderboard){most.first, item, most.second};
  }
  if (most.third == 0 || count > counter[most.third]) {
    return (leaderboard){most.first, most.second, item};
  }
  return most;
}

static leaderboard judgeLeastFrequent(uint16_t* counter, leaderboard least, uint16_t item, uint16_t count) {
  if (least.first == 0 || count < counter[least.first]) {
    return (leaderboard){item, least.first, least.second};
  }
  if (least.second == 0 || count < counter[least.second]) {
    return (leaderboard){least.first, item, least.second};
  }
  if (least.third == 0 || count < counter[least.third]) {
    return (leaderboard){least.first, least.second, item};
  }
  return least;
}

void outputLeaderboardResults(uint16_t* counter) {
  leaderboard most = {0, 0, 0};
  leaderboard least = {0, 0, 0};
  for (int i = 100; i < RANGE; i++) {
    const uint16_t COUNT = counter[i];
    if (COUNT == 0) {continue;}
    most = judgeMostFrequent(counter, most, i, COUNT);
    least = judgeLeastFrequent(counter, least, i, COUNT);
  }
  const uint32_t MOST_PRODUCT = most.first * most.second * most.third;
  const uint32_t LEAST_PRODUCT = least.first * least.second * least.third;
  fprintf(stdout, "Product of three most frequent items: %"PRIu32"\nProduct of three least frequent items: %"PRIu32"\n", MOST_PRODUCT, LEAST_PRODUCT);
}
