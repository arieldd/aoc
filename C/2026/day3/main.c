#include "../../base/vectors.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

DECLARE_VECTOR_OF_TYPE(vb, uint8_t);
DECLARE_VECTOR_OF_TYPE(grid, vb);

grid parse_input(FILE *f);
void print_DATA(grid input);

void solve(grid data, int *p1, int *p2);
void count_squares(grid data, int r, int c, int *p1, int *p2);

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

  int p1, p2;
  solve(data, &p1, &p2);
  printf("Part 1: %d\n", p1);
  printf("Part 2: %d\n", p2);

  return 0;
}

void solve(grid data, int *p1, int *p2) {
  *p1 = 0, *p2 = 0;
  for (int i = 0; i < data.count; ++i) {
    vb row = *grid_at(&data, i);
    for (int j = 0; j < row.count; ++j) {
      if (row.items[j]) {
        count_squares(data, i, j, p1, p2);
      }
    }
  }
}

void count_squares(grid data, int r, int c, int *p1, int *p2) {
  for (int column = c; column >= 0; --column) {
    for (int row = r + 1; row < data.count; ++row) {
      vb next_row = *grid_at(&data, row);
      // Find clockwise rotated lower left corner then check for the other 2
      if (next_row.items[column]) {
        if ( // Clockwise rotated upper right corner
            r + (c - column) < data.count && c + (row - r) < next_row.count &&
            data.items[r + c - column].items[c + row - r] &&
            // Clockwise rotated opposite corner
            row + (c - column) < data.count &&
            column + (row - r) < next_row.count &&
            data.items[row + c - column].items[column + row - r]) {

          if (column == c) // count only straight / non rotated
            (*p1)++;

          (*p2)++;
        }
      }
    }
  }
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
