#include "../../base/hashmap.c"
#include "../../base/vectors.h"
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

DECLARE_VECTOR_OF_TYPE(vl, int64_t);

vl parse_input(FILE *f);
void print_DATA(vl input);
void solve(vl input, int64_t *p1, int64_t *p2);
int64_t part2(vl input);

uint8_t eq(void *a, void *b) {
  int64_t n1 = *((int64_t *)a), n2 = *((int64_t *)b);
  return n1 == n2;
}

uint64_t hash(void *a) {
  uint64_t hash = *((int64_t *)a);
  return hash;
}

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

  vl input = parse_input(f);
  fclose(f);

  int64_t p1, p2;
  solve(input, &p1, &p2);
  printf("Part 1: %ld\n", p1);
  printf("Part 2: %ld\n", p2);

  return 0;
}

vl parse_input(FILE *f) {
  vl vI = vl_init(100);

  int ch;
  int64_t value = 0;
  while ((ch = getc(f)) != EOF) {

    switch (ch) {
    case '\n':
      vl_append(&vI, value);
      value = 0;
      break;
    case ' ':
      continue;
    default:
      value *= 10;
      value += ch - '0';
      break;
    }
  }

  return vI;
}

void print_freq(HashMap *freq, vl input) {
  for (int i = 0; i < input.count; ++i) {
    int64_t *key = vl_at(&input, i);
    int *val = (int *)hm_at(freq, key);
    printf("%ld: %d\n", *key, *val);
  }
}

void solve(vl input, int64_t *p1, int64_t *p2) {
  HashMap freq = hm_create(100, eq, hash);
  for (int i = 0; i < input.count; ++i) {
    int64_t *entry = vl_at(&input, i);
    if (hm_contains(&freq, entry)) {
      int *count = (int *)hm_at(&freq, entry);
      *count += 1;
    } else {
      int *value = malloc(sizeof(int));
      *value = 1;
      hm_insert(&freq, entry, value);
    }
  }

  // Part 1
  int64_t m1 = 0, m2 = 0, m3 = 0;
  int f1 = 0, f2 = 0, f3 = 0;
  for (int i = 0; i < input.count; ++i) {
    int64_t current = input.items[i];
    int count = *(int *)hm_at(&freq, &current);

    if (current == m1 || current == m2 || current == m3)
      continue;

    if (count > f1) {
      m1 = current;
      f1 = count;
    } else if (count > f2) {
      m2 = current;
      f2 = count;
    } else if (count > f3) {
      m3 = current;
      f3 = count;
    }
  }

  *p1 = m1 * m2 * m3;

  // Part 2
  m1 = 0, m2 = 0, m3 = 0;
  f1 = INT_MAX, f2 = INT_MAX, f3 = INT_MAX;
  for (int i = 0; i < input.count; ++i) {
    int64_t current = input.items[i];
    int count = *(int *)hm_at(&freq, &current);

    if (current == m1 || current == m2 || current == m3)
      continue;

    if (count < f1) {
      m2 = m1;
      f2 = f1;
      m1 = current;
      f1 = count;
    } else if (count <= f2) {
      m3 = m2;
      f3 = f2;
      m2 = current;
      f2 = count;
    } else if (count <= f3) {
      m3 = current;
      f3 = count;
    }
  }

  *p2 = m1 * m2 * m3;

  hm_free(&freq);
}

void print_DATA(vl data) {
  for (int i = 0; i < data.count; ++i) {
    printf("%ld\n", *vl_at(&data, i));
  }
}
