#include <stdio.h>

int charToInt(char c) {
  switch (c) {
    case 'r': return 0;
    case 'o': return 1;
    case 'y': return 2;
    case 'g': return 3;
    case 'b': return 4;
    case 'v': return 5;
    default: return -1;
  }
} // charToInt

int main() {
  FILE *file = fopen("input.txt", "r");

  int ch, loc = 0;
  int dist = 0;
  int counts[6] = {0};

  while ((ch = fgetc(file)) != EOF) {
    int v = charToInt(ch);
    if (v < 0) continue;
    counts[v]++;
    dist += 1 + (v + 5 - loc) % 6;
    loc = v;
  }

  fclose(file);

  printf("Part one: %d\n", dist);

  dist = 6 * counts[0];
  int last = 6;
  for (int i = 5; i > 0; --i) {
    if (counts[i] > 0) {
      dist += (counts[i] - 1) * 6 + (i + 6 - last) % 6;
      last = i;
    }
  }

  printf("Part two: %d\n", dist);

  return 0;
} // main

