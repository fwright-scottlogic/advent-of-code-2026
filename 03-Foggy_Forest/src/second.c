#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

#define LENGTH 141

bool isTree(bool coords[LENGTH][LENGTH], uint8_t width, uint8_t height, int8_t x, int8_t y) {
  if (x >= width
    || x < 0
    || y >= height
    || y < 0) {
      return false;
    }
  return coords[y][x];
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
  while ((c = getc(input)) != EOF) {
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
      default:
        (void)fprintf(stderr, "Parse error: got %c\n", c);
        r = 1;
        goto early_return;
    }
  }
  column++;
  for (uint8_t r1 = 0; r1 < row; r1++) {
    for (uint8_t c1 = 0; c1 < column; c1++) {
      if (!coords[r1][c1]) {continue;}
      uint8_t x = 0;
      while (r1 + x < row && c1 + x < column) {
        x++;
        const uint8_t r2 = r1 + x;
        const uint8_t c2 = c1 + x;
        if (!coords[r2][c2]
          || !coords[r2][c1]
          || !coords[r1][c2]) {continue;}
        squares++;
      }
      // for (uint8_t r2 = r1 + 1; r2 < row; r2++) {
      //   for (uint8_t c2 = c1 + 1; c2 < column; c2++) {
      //     // //if (!coords[k][l]) {continue;}
      //     // fprintf(stdout, "HEllo\n");
      //     // const int8_t di = k - i;
      //     // const uint8_t dj = l - j;
      //     // if (!(isTree(coords, x, y, k + dj, l - di) && isTree(coords, x, y, i + dj, j - di))
      //     // || !(isTree(coords, x, y, k + dj, l + di) && isTree(coords, x, y, i + dj, j + di))) {continue;}
      //     // squares++;
      //   }
      // }
    }
  }


  (void)fprintf(stdout, "Number of squares: %"PRIu32"\n", squares);
early_return:
  (void)fclose(input);
  return r;
}
