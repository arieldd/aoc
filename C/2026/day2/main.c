#include "../../base/hashmap.c"
#include "../../base/vectors.h"
#include <assert.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

DECLARE_VECTOR_OF_TYPE(str, char);

str parse_input(FILE *f);
void print_instr(str input);
int part1(str instr);
int part2(str instr);

int reorder_dist(char colour, HashMap *freq);

uint8_t eq(void *a, void *b) { return (*(char *)a) == (*(char *)b); }

uint64_t hash(void *a) { return (*(char *)a); }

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
  fclose(f);

  int p1 = part1(instr), p2 = part2(instr);
  printf("Part 1: %d\n", p1);
  printf("Part 2: %d\n", p2);

  return 0;
}

const char *waypoints = "roygbv";

int part1(str instr) {
  int current = 0, dist = 0;

  for (int i = 0; i < instr.count; ++i) {
    char next = instr.items[i];
    if (waypoints[current] == next)
      dist += 6;
    else {
      do {
        dist += 1;
        current++;
        current %= 6;
      } while (waypoints[current] != next);
    }
  }

  return dist;
}

int part2(str instr) {
  HashMap freq = hm_create(100, eq, hash);

  for (int i = 0; i < instr.count; ++i) {
    char *colour = str_at(&instr, i);
    if (hm_contains(&freq, colour)) {
      (*(int *)hm_at(&freq, colour))++;
    } else {
      int *count = malloc(sizeof(int));
      *count = 1;
      hm_insert(&freq, colour, count);
    }
  }

  int dist = reorder_dist('r', &freq);

  hm_free(&freq);
  return dist;
}

int reorder_dist(char colour, HashMap *freq) {
  int step = 6, index = 0;
  for (int i = 0; i < step; ++i) {
    if (waypoints[i] == colour) {
      index = i;
      break;
    }
  }

  while (step) {
    int next = (index + step) % 6;
    char candidate = waypoints[next];
    if (hm_contains(freq, &candidate)) {
      int *count = hm_at(freq, &candidate);
      if (*count) {
        (*count)--;
        return step + reorder_dist(candidate, freq);
      }
    }
    step--;
  }
  return 0;
}

str parse_input(FILE *f) {
  str instr = str_init(100);

  int ch;
  while ((ch = getc(f)) != EOF) {
    if (ch == 0 || ch == ' ' || ch == '\n')
      continue;
    str_append(&instr, ch);
  }

  return instr;
}

void print_instr(str data) {
  for (int i = 0; i < data.count; ++i) {
    printf("%c", *str_at(&data, i));
  }
  printf("\n");
}
