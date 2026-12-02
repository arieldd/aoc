#include "../../base/vectors.h"
#include <stdio.h>

DECLARE_VECTOR_OF_TYPE(str, char);

str parse_input(FILE *f);
void print_instr(str input);
int part1(str instr);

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

  str instr = parse_input(f);
  print_instr(instr);

  fclose(f);

  int p1 = part1(instr), p2;
  printf("Part 1: %d\n", p1);
  printf("Part 2: %d\n", p2);

  return 0;
}

int part1(str instr) {
  int current = 0, dist = 0;

  char *waypoints = "roygbv";

  for (int i = 0; i < instr.count; ++i) {
    char next = instr.items[i];
    printf("next: %c\n", next);
    if (waypoints[current] == next)
      dist += 6;
    else {
      do {
        dist += 1;
        current++;
        current %= 6;
        // printf("current: %c next: %c\n", waypoints[current], next);
      } while (waypoints[current] != next);
    }
  }

  return dist;
}

str parse_input(FILE *f) {
  str vI = str_init(100);

  int ch;
  while ((ch = getc(f)) != EOF) {
    if (ch == 0 || ch == ' ' || ch == '\n')
      continue;
    str_append(&vI, ch);
  }

  return vI;
}

void print_instr(str data) {
  for (int i = 0; i < data.count; ++i) {
    printf("%c", *str_at(&data, i));
  }
  printf("\n");
}
