#include <stdio.h>
#include <stdlib.h>

char *readFile(int *width, int *height, FILE *file);

int main() {
  FILE *file = fopen("input.txt", "r");
  if (file == NULL) return 1;
  int width, height;
  char *data = readFile(&width, &height, file);
  fclose(file);
  if (data == NULL) return 1;

  int size = width * height;

  int rightCount = 0; // part one
  int fullCount = 0;  // part two

  for (int idx = 0; idx < size; ++idx) {
    if (data[idx] == '#') {
      int i = idx % width;
      int j = idx / width;

      /*
         Coordinates of square:
         (i, j)          (i + x, j + y)

         (i - y, j + x)  (i + x - y, j + x + y)
      */

      for (int x = 1; i + x < width && j + x < height; ++x) {
        for (int y = 0; y <= i && j + x + y < height; ++y) {
          int oc = i + x - y + (j + x + y) * width;
          int rc = i + x + (j + y) * width;
          int lc = i - y + (j + x) * width;
          if (data[oc] == '#' && data[rc] == '#' && data[lc] == '#') {
            ++fullCount;
            if (y == 0) ++rightCount;
          }
        }
      }
    }
  }

  free(data);

  printf("Part One: %d\n", rightCount);
  printf("Part Two: %d\n", fullCount);

  return 0;
} // main

char *readFile(int *width, int *height, FILE *file) {
  int w = 0, h = 0;

  size_t index = 0;
  size_t size = 128;

  char *data = malloc(size);
  if (data == NULL) return NULL;

  int ch;
  while ((ch = fgetc(file)) != EOF) {
    if (ch == '\r') continue;
    if (ch == '\n') { *width = w; w = 0; ++h; continue; }

    if (index == size) {
      size *= 2;
      char *tmp = realloc(data, size);
      if (!tmp) {
        free(data);
        return NULL;
      }
      data = tmp;
    }

    data[index++] = (char) ch;
    ++w;
  }

  if (w > 0) { // for if the input doesn't end with \n
    *width = w;
    ++h;
  }

  *height = h;

  return data;
}
