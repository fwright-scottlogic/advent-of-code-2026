#include <inttypes.h>
#include <stdio.h>
#define RANGE 1000

int16_t popMostFrequent(uint16_t* counter) {
  uint16_t maxCount = 0;
  int16_t maxItem = -1;
  for (int i = 0; i < RANGE; i++) {
    const uint16_t COUNT = counter[i];
    if (COUNT > maxCount) {
      maxCount = COUNT;
      maxItem = i;
    }
  }
  if (maxItem > 0) {
    counter[maxItem] = 0;
  }
  return maxItem;
}

int16_t popLeastFrequent(uint16_t* counter) {
  uint16_t minCount = 1000;
  int16_t minItem = -1;
  for (int i = 0; i < RANGE; i++) {
    const uint16_t COUNT = counter[i];
    if (COUNT > 0 && COUNT < minCount) {
      minCount = COUNT;
      minItem = i;
    }
  }
  if (minItem > 0) {
    counter[minItem] = 0;
  }
  return minItem;
}

void initialiseCounter(uint16_t* counter) {
  for (int i = 0; i < RANGE; i++) {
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
    currentInt = currentInt * 10 + (currentChar - '0');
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

  {
    const uint32_t PRODUCT = popMostFrequent(counter) * popMostFrequent(counter) * popMostFrequent(counter);
    fprintf(stdout, "Product of three most frequent items: %"PRIu32"\n", PRODUCT);
  }
  {
    // This will output the wrong answer if one of the three least frequent items also happens to be one of the most frequent.
    const uint32_t PRODUCT = popLeastFrequent(counter) * popLeastFrequent(counter) * popLeastFrequent(counter);
    fprintf(stdout, "Product of three least frequent items: %"PRIu32"\n", PRODUCT);
  }
  return 0;
}
