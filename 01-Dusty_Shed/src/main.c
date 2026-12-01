#include <inttypes.h>
#include <stdio.h>
#define k 3

int16_t popMostFrequent(uint16_t* counter) {
  uint16_t maxCount = 0;
  int16_t maxItem = -1;
  for (int i = 0; i < 1000; i++) {
    const uint8_t COUNT = counter[i];
    if (COUNT > maxCount) {
      maxCount = COUNT;
      maxItem = i;
    }
  }
  counter[maxItem] = 0;
  return maxItem;
}

int16_t popLeastFrequent(uint16_t* counter) {
  uint16_t minCount = 1000;
  int16_t minItem = -1;
  for (int i = 0; i < 1000; i++) {
    const uint8_t COUNT = counter[i];
    if (COUNT > 0 && COUNT < minCount) {
      minCount = COUNT;
      minItem = i;
    }
  }
  counter[minItem] = 0;
  return minItem;
}

void getCountsFromInput(FILE* input, uint16_t* counter) {
  uint16_t currentInt = 0;
  char currentChar;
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

  uint16_t counter[1000];
  for (int i = 0; i < 1000; i++) {
    counter[i] = 0;
  }
  (void)getCountsFromInput(input, counter);  
  (void)fclose(input);
  
  {
    const uint32_t PRODUCT = popMostFrequent(counter) * popMostFrequent(counter) * popMostFrequent(counter);
    fprintf(stdout, "Product of three most frequent items: %"PRIu32"\n", PRODUCT);
  }
  {
    const uint32_t PRODUCT = popLeastFrequent(counter) * popLeastFrequent(counter) * popLeastFrequent(counter);
    fprintf(stdout, "Product of three least frequent items: %"PRIu32"\n", PRODUCT);
  }
  return 0;
}