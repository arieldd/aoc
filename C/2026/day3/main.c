#include "../../base/vectors.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

DECLARE_VECTOR_OF_TYPE(vb, uint8_t);
DECLARE_VECTOR_OF_TYPE(grid, vb);

grid parse_input(FILE *f);
void print_DATA(grid input);

int64_t part1(grid data);
int64_t part2(grid data);
int64_t count_squares(grid data, int r, int c);

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Please specify an input file\n");
    return 1;
  }

  FILE *f = fopen(argv[1], "r+");
  if (f == NULL) {
    printf("Input file not found");
    return 1;
  }

  grid data = parse_input(f);

  fclose(f);

  // print_DATA(data);

  int64_t p1 = part1(data), p2 = 0;
  printf("Part 1: %lld\n", p1);
  printf("Part 2: %lld\n", p2);

  return 0;
}

int64_t part1(grid data) {
  int64_t squares = 0;
  for (int i = 0; i < data.count; ++i) {
    vb row = *grid_at(&data, i);
    for (int j = 0; j < row.count; ++j) {
      if (row.items[j]) {
        squares += count_squares(data, i, j);
      }
    }
  }
  return squares;
}

int64_t count_squares(grid data, int r, int c) {
  int64_t result = 0;
  vb row = *grid_at(&data, r);
  int index = r + 1;
  for (int i = r + 1; i < data.count; ++i) {
    vb next_row = *grid_at(&data, i);
    if (next_row.items[c]) {
      int side = i - r;
      if (c + side < row.count && row.items[c + side] &&
          next_row.items[c + side]) {
        result++;
      }
    }
  }
  return result;
}

grid parse_input(FILE *f) {
  grid vI = grid_init(100);

  vb row = vb_init(100);
  int ch;
  while ((ch = getc(f)) != EOF) {
    switch (ch) {
    case '\n':
      grid_append(&vI, row);
      row = vb_init(100);
      break;
    case '#':
      vb_append(&row, 1);
      break;
    case '.':
      vb_append(&row, 0);
      break;
    default:
      assert(0 && "We should not be here");
    }
  }

  return vI;
}

void print_DATA(grid data) {
  for (int i = 0; i < data.count; ++i) {
    vb row = *grid_at(&data, i);
    for (int j = 0; j < row.count; ++j) {
      char cell = (row.items[j]) ? '#' : '.';
      printf("%c", cell);
    }
    printf("\n");
  }
}
