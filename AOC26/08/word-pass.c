#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>

/*
  Word Pass
  (Number theory, recursion)

  I think this is going to be more manageable.
  Just recurse back until you're in the seed.
*/

bool readFile(FILE *file, char *seed, int *sLen, int *start, int *pLen);
int idxAt(int64_t loc, int sLen);
void printPassword(const char *seed, int64_t first, int pLen, int sLen);

int main() {
  char seed[16];
  int sLen, pLen;
  int start;

  FILE *file = fopen("input.txt", "r");

  if (!file) return 1;
  bool loaded = readFile(file, seed, &sLen, &start, &pLen);
  fclose(file);
  if (!loaded) return 1;

  int64_t first = (int64_t)start - 1;
  printf("Part One: ");
  printPassword(seed, first, pLen, sLen);
  printf("Part Two: ");
  printPassword(seed, first + INT64_C(100000000000000), pLen, sLen);

  return 0;
} // main

int idxAt(int64_t loc, int sLen) {
  if (loc < (int64_t)sLen) return loc;
  double d = loc - sLen;
  /*
    x^2 + x - 2 * d = 0
    x = (-1 + sqrt(1 + 8 * d)) / 2
  */
  int64_t layer = floor((-1.0 + sqrt(1.0 + 8.0 * d)) / 2.0);
  int64_t offset = d - (layer * (layer + 1)) / 2;
  return idxAt(2 * layer - offset, sLen);
}

void printPassword(const char *seed, int64_t first, int pLen, int sLen) {
  for (int i = 0; i < pLen; ++i)
    putchar(seed[idxAt(first + i, sLen)]);
  putchar('\n');
}

bool readFile(FILE *file, char *seed, int *sLen, int *start, int *pLen) {
  char line[64];
  char extra;

  fgets(line, sizeof(line), file);
  if (sscanf(line, "Seed: %15s %c", seed, &extra) != 1)
    return false;
  fgets(line, sizeof(line), file);
  if (sscanf(line, "Password start: %d %c", start, &extra) != 1)
    return false;
  fgets(line, sizeof(line), file);
  if (sscanf(line, "Password length: %d %c", pLen, &extra) != 1)
    return false;

  *sLen = (int)strlen(seed);
  return true;
} // readFile

