#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *key;
  size_t val;
} Entry;

typedef struct {
  int capacity;
  int count;
  Entry entries[];
} StringMap;

static uint32_t hashString(const char *s) {
  uint32_t hash = 2166136261u;
  while (*s) {
    hash ^= (unsigned char)*s++;
    hash *= 16777619u;
  }
  return hash;
}

static Entry *findEntry(StringMap *map, const char *key) {
  int i = hashString(key) % map->capacity;
  while (map->entries[i].key && strcmp(map->entries[i].key, key) != 0)
    i = (i + 1) % map->capacity;
  return &map->entries[i];
}

static bool growMap(StringMap **map) {
  StringMap *old = *map;
  if (old && old->capacity > INT_MAX / 2) return false;
  int capacity = old ? old->capacity * 2 : 16;
  if ((size_t)capacity > (SIZE_MAX - sizeof(StringMap)) / sizeof(Entry)) return false;
  StringMap *grown = calloc(1, sizeof *grown + (size_t)capacity * sizeof(Entry));
  if (!grown) return false;
  grown->capacity = capacity;
  if (old) {
    grown->count = old->count;
    for (int i = 0; i < old->capacity; ++i) {
      Entry entry = old->entries[i];
      if (entry.key) *findEntry(grown, entry.key) = entry;
    }
  }
  free(old);
  *map = grown;
  return true;
}

bool stringMapSetIndex(StringMap **map, const char *key, size_t val) {
  if (!map || !key) return false;
  Entry *entry = *map ? findEntry(*map, key) : NULL;
  if (!entry || !entry->key) {
    char *copy = malloc(strlen(key) + 1);
    if (!copy) return false;
    strcpy(copy, key);
    if (!*map || (*map)->count >= (*map)->capacity / 2) {
      if (!growMap(map)) {
        free(copy);
        return false;
      }
      entry = findEntry(*map, copy);
    }
    entry->key = copy;
    ++(*map)->count;
  }
  entry->val = val;
  return true;
}

bool stringMapGetIndex(StringMap *map, const char *key, size_t *index) {
  if (!map || !key) return false;
  Entry *entry = findEntry(map, key);
  if (!entry->key) return false;
  if (index) *index = entry->val;
  return true;
}

void stringMapFree(StringMap *map) {
  for (int i = 0; map && i < map->capacity; ++i)
    free(map->entries[i].key);
  free(map);
}
