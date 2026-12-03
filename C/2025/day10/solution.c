#include "../../base/hashmap.c"
#include "../../base/vectors.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define bool uint8_t
#define u32 uint32_t
#define u64 uint64_t

#define MIN(x, y) ((x) < (y) ? (x) : (y))

DECLARE_VECTOR_OF_TYPE(vi, u32)
bool eq_vi(void *v1, void *v2) {
  vi *a = (vi *)v1, *b = (vi *)v2;
  if (a->count != b->count)
    return 0;
  for (u32 i = 0; i < a->count; i++) {
    if (a->items[i] != b->items[i])
      return 0;
  }
  return 1;
}

u64 hash(void *key) {
  vi *entry = (vi *)key;
  u64 hashed = 0;
  u64 factor = 31;
  for (u32 i = 0; i < entry->count; i++) {
    hashed += entry->items[i] * factor;
    factor *= factor;
  }
  return hashed;
}

typedef struct {
  u32 value, group;
} Button;
DECLARE_VECTOR_OF_TYPE(vb, Button)

typedef struct {
  vi lights;
  vb buttons;
  vi joltage;
  u32 last_button;
} Diagram;
DECLARE_VECTOR_OF_TYPE(vd, Diagram)

void print_diagrams(vd *);
vd parse_input(FILE *);
void solve(vd *, u64 *, u64 *);
u64 min_lights(Diagram *);
u64 min_lights_rec(Diagram *, u64, u32, vi *state);
u64 min_joltage(Diagram *);
u64 min_joltage_rec(Diagram *, u64, u32, vi *state, HashMap *cache);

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

  vd diagrams = parse_input(f);
  fclose(f);

  u64 p1, p2;
  solve(&diagrams, &p1, &p2);
  printf("Part 1: %ld\n", p1);
  printf("Part 2: %ld\n", p2);

  return 0;
}

void solve(vd *diagrams, u64 *p1, u64 *p2) {
  for (int i = 0; i < diagrams->count; i++) {
    *p1 += min_lights(&diagrams->items[i]);
    *p2 += min_joltage(&diagrams->items[i]);
  }
}

u64 min_lights(Diagram *diagram) {
  vi state = vi_init(diagram->lights.count);
  state.count = diagram->lights.count;
  return min_lights_rec(diagram, 0, 0, &state);
}

u64 min_lights_rec(Diagram *diagram, u64 presses, u32 button, vi *state) {
  if (eq_vi(&diagram->lights, state))
    return presses;

  if (button > diagram->last_button)
    return INT32_MAX;

  vi new_state = vi_init(state->count);
  for (int i = 0; i < state->count; i++) {
    u32 value = state->items[i];

    for (int j = 0; j < diagram->buttons.count; j++) {
      Button current = diagram->buttons.items[j];
      if (current.group == button && current.value == i) {
        value = !value;
        break;
      }
    }
    vi_append(&new_state, value);
  }

  u64 not_pressing = min_lights_rec(diagram, presses, button + 1, state),
      pressing = min_lights_rec(diagram, presses + 1, button + 1, &new_state);

  vi_free(new_state);

  return MIN(pressing, not_pressing);
}

u64 min_joltage(Diagram *diagram) {

  HashMap cache = hm_create(100, &eq_vi, &hash);
  vi state = vi_init(diagram->lights.count);
  state.count = diagram->lights.count;

  u64 result = min_joltage_rec(diagram, 0, 0, &state, &cache);

  vi_free(state);
  hm_free(&cache);

  return result;
}

u64 min_joltage_rec(Diagram *diagram, u64 presses, u32 button, vi *state,
                    HashMap *cache) {
  if (eq_vi(&diagram->joltage, state))
    return presses;

  if (button > diagram->last_button)
    return INT32_MAX;

  if (hm_contains(cache, state)) {
    return *(u64 *)hm_at(cache, state);
  }

  u64 *result = malloc(sizeof(u64));

  hm_insert(cache, state, result);
  return *result;
}

void print_diagrams(vd *diagrams) {
  for (int i = 0; i < diagrams->count; i++) {
    for (int j = 0; j < diagrams->items[i].lights.count; j++) {
      printf("%d", diagrams->items[i].lights.items[j]);
    }
    printf(" ");
    for (int j = 0; j < diagrams->items[i].buttons.count; j++) {
      printf("%d-%d ", diagrams->items[i].buttons.items[j].value,
             diagrams->items[i].buttons.items[j].group);
    }
    printf(" %d ", diagrams->items[i].last_button);
    for (int j = 0; j < diagrams->items[i].joltage.count; j++) {
      printf("%d ", diagrams->items[i].joltage.items[j]);
    }
    printf("\n");
  }
}

vd parse_input(FILE *f) {

  vd result = vd_init(100);

  int ch, //
      value = 0,
      state = 0, // 0 = read lights, 1 = read buttons, 2 = read joltage
      button_idx = -1;

  Diagram current;
  while ((ch = getc(f)) != EOF) {
    // Do some stuff
    switch (ch) {
    case '[':
      // New line, initialise the next diagram
      current = (Diagram){.lights = vi_init(10),
                          .buttons = vb_init(10),
                          .joltage = vi_init(10)};
      state = 0;
      value = 0;
      button_idx = -1;
      break;
    case ']':
      state = 1;
      break;
    case '.':
    case '#':
      vi_append(&current.lights, (ch == '.') ? 0 : 1);
      break;
    case ',':
      if (state == 1) {
        vb_append(&current.buttons,
                  (Button){.value = value, .group = button_idx});
      } else if (state == 2) {
        vi_append(&current.joltage, value);
      }
      value = 0;
      break;
    case '(':
      button_idx++;
      break;
    case ')':
      vb_append(&current.buttons,
                (Button){.value = value, .group = button_idx});
      value = 0;
      break;
    case '{':
      state = 2;
      break;
    case '}':
      vi_append(&current.joltage, value);
      // Add the completed diagram to the list
      current.last_button = button_idx;
      vd_append(&result, current);
      break;
    case ' ':
      break;
    default:
      value *= 10;
      value += ch - '0';
      break;
    }
  }

  return result;
}
