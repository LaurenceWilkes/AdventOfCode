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

  int ch, loc = 0, dist = 0;
  int count = 0, m = 6;

  while ((ch = fgetc(file)) != EOF) {
    int v = charToInt(ch);
    if (v < 0) continue;

    dist += 1 + (v + 5 - loc) % 6;
    loc = v;

    if (v > 0 && v < m) m = v;
    count++;
  }

  fclose(file);

  printf("Part one: %d\n", dist);

  printf("Part two: %d\n", 6 * (count - 1) + m);

  return 0;
} // main

