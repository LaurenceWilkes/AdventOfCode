#include <stdio.h>
#include <stdlib.h>

char *readFile(FILE *file, int **lens, int *lines);

int minInstructions(char *data, int len);

int main() {
  int lines;
  int *lens;
  FILE *file = fopen("input.txt", "r");
  if (!file) return 1;
  char *codes = readFile(file, &lens, &lines);
  if (!codes) { fclose(file); return 1; }
  fclose(file);

  size_t offset = 0;

  int total = 0;
  for (int i = 0; i < lines; ++i) {
    total += minInstructions(codes + offset, lens[i]);
    offset += lens[i];
  }

  printf("Part One: %d\n", total);

  printf("Part Two: %d\n", minInstructions(codes, offset));

  free(codes);
  free(lens);

  return 0;
} // main

int minInstructions(char *data, int len) {
  for (int trial = 1; trial < len; ++trial) {
    for (int rem = 0; rem < trial; ++rem) {
      char val = '?';
      for (int x = rem; x < len; x += trial) {
        char c = data[x];
        if (c == '?') continue;
        if (val == '?') val = c;
        else if (c != val) goto nextTrial;
      }
    }
    return trial;
    nextTrial:;
  }
  return len;
}

char *readFile(FILE *file, int **lens, int *lines) {
  size_t codesLen = 0;
  size_t codesSize = 128;
  size_t lensLen = 0;
  size_t lensSize = 16;

  char *codes = malloc(codesSize * sizeof(char));
  if (!codes) return NULL;
  *lens = malloc(lensSize * sizeof(int));
  if (!*lens) goto fail;

  int ch;
  int curLen = 0;

  while ((ch = fgetc(file)) != EOF) {
    if (ch == '\r') continue;
    if (ch == '\n') {
      if (lensLen == lensSize) {
        lensSize *= 2;
        int *tmpLens = realloc(*lens, lensSize * sizeof(int));
        if (!tmpLens) goto fail;
        *lens = tmpLens;
      }
      (*lens)[lensLen++] = curLen;
      curLen = 0;
      continue;
    }

    if (codesLen == codesSize) {
      codesSize *= 2;
      char *tmpCodes = realloc(codes, codesSize * sizeof(char));
      if (!tmpCodes) goto fail;
      codes = tmpCodes;
    }

    codes[codesLen++] = (char) ch;
    ++curLen;
  }

  if (curLen > 0) { // for no trailing \n
    if (lensLen == lensSize) {
      lensSize *= 2;
      int *tmpLens = realloc(*lens, lensSize * sizeof(int));
      if (!tmpLens) goto fail;
      *lens = tmpLens;
    }
    (*lens)[lensLen++] = curLen;
  }

  *lines = (int) lensLen;
  return codes;

fail:
  free(*lens);
  free(codes);
  return NULL;
}
