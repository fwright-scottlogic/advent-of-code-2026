#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

#define LENGTH 141

bool isTree(bool coords[LENGTH][LENGTH], uint8_t width, uint8_t height, uint16_t row, uint16_t column) {
  if (column >= width
    || row >= height) {
      return false;
    }
  return coords[row][column];
}

int main(void) {
  FILE* input = fopen("./bin/input", "r");
  if (input == NULL) {
    (void)fprintf(stderr, "Could not find file 'input' in binary directory.");
    return 1;
  }
  int c, r = 0;
  uint8_t row = 0, column = 0;
  bool coords[LENGTH][LENGTH];
  uint32_t squares = 0;
  while ((c = getc(input))) {
    switch (c) {
      case '#':
        coords[row][column++] = true;
        break;
      case '.':
        coords[row][column++] = false;
        break;
      case '\n':
        row++;
        column = 0;
        break;
      case EOF:
        row++;
        goto break_loop;
      default:
        (void)fprintf(stderr, "Parse error: got %c\n", c);
        r = 1;
        goto early_return;
    }
  }
break_loop:
  for (uint8_t r1 = 0; r1 < row; r1++) {
    for (uint8_t c1 = 0; c1 < column; c1++) {
      if (!coords[r1][c1]) {continue;}
      for (uint8_t r2 = 0; r2 <= r1; r2++) {
        const uint8_t DELTA_ROW = r1 - r2;
        for (uint8_t c2 = c1 + 1; c2 < column; c2++) {
          if (!coords[r2][c2]) {continue;}
          const uint8_t DELTA_COLUMN = c2 - c1;
          if (isTree(coords, column, row, r1 + DELTA_COLUMN, c1 + DELTA_ROW) && isTree(coords, column, row, r2 + DELTA_COLUMN, c2 + DELTA_ROW)) {
            squares++;
          }
        }
      }
    }
  }
  (void)fprintf(stdout, "Number of squares: %"PRIu32"\n", squares);
early_return:
  (void)fclose(input);
  return r;
}
