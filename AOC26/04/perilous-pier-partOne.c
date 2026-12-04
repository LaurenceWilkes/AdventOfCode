#include <stdio.h>
#include <stdlib.h>

#define MAX_CODE 16

typedef struct {
  char data[MAX_CODE];
  int len;
} Barcode;

Barcode *readFile(FILE *file, int *lines);

int minInstructions(Barcode *b);

int main() {
  int lines;
  FILE *file = fopen("input.txt", "r");
  Barcode *codes = readFile(file, &lines);
  if (!codes) { fclose(file); return 1; }
  fclose(file);

  int total = 0;
  for (int i = 0; i < lines; ++i) {
    total += minInstructions(&codes[i]);
  }

  free(codes);

  printf("Part One: %d\n", total);

  return 0;
} // main


int minInstructions(Barcode *b) {
  for (int trial = 1; trial < b->len; ++trial) {
    for (int rem = 0; rem < trial; ++rem) {
      char val = '?';
      for (int x = rem; x < b->len; x += trial) {
        char c = b->data[x];
        if (c == '?') continue;
        if (val == '?') val = c;
        else if (c != val) goto nextTrial;
      }
    }
    return trial;
    nextTrial:;
  }
  return b->len;
}

Barcode *readFile(FILE *file, int *lines) {
  size_t codesLen = 0;
  size_t codesSize = 128;

  Barcode *codes = malloc(codesSize * sizeof(Barcode));
  if (!codes) return NULL;

  int ch;
  int tmpLen = 0;

  while ((ch = fgetc(file)) != EOF) {
    if (ch == '\r') continue;
    if (ch == '\n') {
      if (codesLen + 1 == codesSize) {
        codesSize *= 2;
        Barcode *tmp = realloc(codes, codesSize * sizeof(Barcode));
        if (!tmp) {
          free(codes);
          return NULL;
        }
        codes = tmp;
      }
      codes[codesLen++].len = tmpLen;
      tmpLen = 0;
      continue;
    }

    if (tmpLen == MAX_CODE) { free(codes); return NULL; }
    codes[codesLen].data[tmpLen++] = (char) ch;
  }

  if (tmpLen > 0) codes[codesLen++].len = tmpLen;

  *lines = (int) codesLen;
  return codes;
}
