#include <inttypes.h>
#include <stdio.h>

#include "constants.h"
#include "leaderboard.h"

void initialiseCounter(uint16_t* counter) {
  counter[0] = 0;
  for (int i = 100; i < RANGE; i++) {
    counter[i] = 0;
  }
}

void getCountsFromInput(FILE* input, uint16_t* counter) {
  uint16_t currentInt = 0;
  int currentChar;
  while ((currentChar = getc(input)) != EOF) {
    if (currentChar == '\n') {
      counter[currentInt]++;
      currentInt = 0;
      continue;
    }
    currentInt = currentInt * 10 + ((char)currentChar - '0');
  }
}

int main(void) {
  FILE* input = fopen("./bin/input", "r");
  if (input == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.");
    return 1;
  }
  uint16_t counter[RANGE];
  initialiseCounter(counter);
  getCountsFromInput(input, counter);  
  (void)fclose(input);
  outputLeaderboardResults(counter);
  return 0;
}
