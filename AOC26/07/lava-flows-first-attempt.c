#include <stdio.h>
#include "../common/string_map.c"

/*
   Lava Flows
   (geometry, linear algebra)

   Part one: find the coordinates of the shovel.
   - Hint was that there are lots of false paths? But there's only ~700 lines
   so that doesn't seem like the biggest issue for part one? But then it does
   require up to O(n^2).
   - This would then imply that I should search starting from the SHOVEL.
   - It would be very helpful to have a map...

   Part two:
   - I tried playing with other ways of solving the equations but it seems it
   isn't that simple... This is the solution of a big linear system.

*/

typedef struct {
  char type; // a - absolute, t - translation, m - midpoint
  int x, y;
  char first[16], second[16];
} Rule;

void populateMap(FILE *file, StringMap **map);
Rule *resolve(char name[], StringMap *map);

int main() {
  StringMap *map = NULL;
  FILE *file = fopen("input.txt", "r");
  if (!file) return 1;
  populateMap(file, &map);
  if (!map) stringMapFree(map);
  fclose(file);

  Rule *shovel = resolve("SHOVEL", map);
  printf("Part One: %d,%d", shovel->x, shovel->y);

  Rule *cross = resolve("X", map);
  printf("Part Two: %d,%d", cross->x, cross->y);

  stringMapFree(map);

  return 0;
} // main

Rule *resolve(char name[], StringMap *map) {
  Rule *val = stringMapGet(map, name);
  if (val->type == 'a') {
    return val;
  } else if (val->type == 't') {
    Rule *other = resolve(val->first, map);
    val->x += other->x;
    val->y += other->y;
    val->type = 'a';
    return val;
  } else if (val->type == 'm') {
    Rule *first = resolve(val->first, map);
    Rule *second = resolve(val->second, map);
    val->x = (first->x + second->x) / 2;
    val->y = (first->y + second->y) / 2;
    val->type = 'a';
    return val;
  } else if (val->type = 'e') {
    Rule *first = resolve(val->first, map);
    Rule *second = resolve(val->second, map);
    val->x = 2 * second->x - first->x;
    val->y = 2 * second->y - first->y;
    val->type = 'a';
    return val;
  }
}

void populateMap(FILE *file, StringMap **map) {
  char line[64];
  while (fgets(line, sizeof(line), file)) {
    char name[16];
    Rule r = {0};
    if (sscanf(line, "%15s is at %d,%d", name, &r.x, &r.y) == 3) {
      r.type = 'a';
    } else if (sscanf(line, "%15s is %d,%d from %15s", name, &r.x, &r.y, r.first) == 4) {
      r.type = 't';
    } else if (sscanf(line, "%15s is between %15s and %15s", name, r.first, r.second) == 3) {
      r.type = 'm';
    } else {
      goto fail;
    }
    Rule *saved = malloc(sizeof *saved);
    if (saved == NULL) goto fail;
    *saved = r;
    if (!stringMapSet(map, name, saved)) {
        free(saved);
        goto fail;
    }
  }
  rewind(file);
  while (fgets(line, sizeof(line), file)) {
    char name[16];
    int x, y;
    Rule r = {0};
    if (sscanf(line, "%15s is at %d,%d", name, &r.x, &r.y) == 3) {
      continue;
    } else if (sscanf(line, "%15s is %d,%d from %15s", r.first, &x, &y, name) == 4) {
      Rule *backrule = stringMapGet(*map, name);
      if (backrule) continue;
      r.type = 't';
      r.x = -x;
      r.y = -y;
    } else if (sscanf(line, "%15s is between %15s and %15s", name, r.first, r.second) == 3) {
      continue;
    } else {
      goto fail;
    }
    Rule *saved = malloc(sizeof *saved);
    if (saved == NULL) goto fail;
    *saved = r;
    if (!stringMapSet(map, name, saved)) {
        free(saved);
        goto fail;
    }
  }
  rewind(file);
  while (fgets(line, sizeof(line), file)) {
    char name[16], first[16], second[16];
    int x, y;
    Rule r = {0};
    if (sscanf(line, "%15s is at %d,%d", name, &r.x, &r.y) == 3) {
      continue;
    } else if (sscanf(line, "%15s is %d,%d from %15s", r.first, &x, &y, name) == 4) {
      continue;
    } else if (sscanf(line, "%15s is between %15s and %15s", name, first, second) == 3) {
      Rule *brFirst = stringMapGet(*map, first);
      if (!brFirst) {
        Rule r = (Rule){.type = 'e', .first = second, .second = name};
        r.type = 'e';
        Rule *saved = malloc(sizeof *saved);
        if (saved == NULL) goto fail;
        *saved = r;
        if (!stringMapSet(map, name, saved)) {
            free(saved);
            goto fail;
        }
      }
      Rule *brSecond = stringMapGet(*map, second);
      if (!brSecond) {
        Rule r = (Rule){.type = 'e', .first = first, .second = name};
        r.type = 'e';
        Rule *saved = malloc(sizeof *saved);
        if (saved == NULL) goto fail;
        *saved = r;
        if (!stringMapSet(map, name, saved)) {
            free(saved);
            goto fail;
        }
      }

    } else {
      goto fail;
    }
  }
  if (ferror(file)) {
fail:
    stringMapFree(*map);
  }
} // populateMap

