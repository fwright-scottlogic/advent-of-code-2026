#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

#define length 141

// run only if coords[y][x] == true
uint32_t checkForSquares(bool coords[length][length], uint8_t x, uint8_t y) {
  uint32_t squares = 0;
  for (uint8_t i = 0; i <= y; i++) {
    for (uint8_t j = 0; j <= x; j++) {
      if (y == i && x == j) {continue;}
      if (y - i != x - j) {continue;}
      if (!coords[i][j]) {continue;}
      if (!(coords[i][x] && coords[y][j])) {continue;}
      squares++;
    }
  }
  return squares;
}

int main(void) {
  FILE* input = fopen("./bin/input", "r");
  if (input == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.");
    return 1;
  }
  int c, r = 0;
  uint8_t x = 0, y = 0;
  bool coords[length][length];
  uint32_t squares = 0;
  while ((c = getc(input)) != EOF) {
    switch (c) {
      case '#':
        coords[y][x] = true;
        squares += checkForSquares(coords, x++, y);
        break;
      case '.':
        coords[y][x++] = false;
        break;
      case '\n':
        y++;
        x = 0;
        break;
      default:
        fprintf(stderr, "Parse error: got %c\n", c);
        r = 1;
        goto early_return;
    }
  }
  y++;
  fprintf(stdout, "Number of squares: %"PRIu32"\n", squares);
early_return:
  (void)fclose(input);
  return r;
}