#include <limits.h>
#include <math.h>
#include <stdio.h>
#include "../common/hash-map.c"

/*
   Lava Flows
   (geometry, linear algebra)

   Part one: Follow the path for the coordinates of the shovel.

   Part two: You have to solve the linear system!
*/

typedef struct {
  int rows, cols, width;
  double *data;
} Matrix;

typedef struct {
  double x, y;
} Coord;

bool readFile(FILE *file, StringMap **map, Matrix *out);
void gaussJordan(Matrix m, Coord coords[]);

int main() {
  FILE *file = fopen("input.txt", "r");
  if (!file) return 1;
  StringMap *map = NULL;
  Matrix m = {0};
  bool loaded = readFile(file, &map, &m);
  fclose(file);

  Coord *coords = malloc(m.cols * sizeof(Coord));
  gaussJordan(m, coords);
  size_t i;
  stringMapGetIndex(map, "SHOVEL", &i);
  printf("Part One: %.0f,%.0f\n", coords[i].x, coords[i].y);
  stringMapGetIndex(map, "X", &i);
  printf("Part Two: %.0f,%.0f\n", coords[i].x, coords[i].y);

  free(coords);
  free(m.data);
  stringMapFree(map);
  return loaded ? 0 : 1;
} // main

bool readFile(FILE *file, StringMap **map, Matrix *out) {
  char line[64];
  int rows = 0;
  int cols = 0;
  int x, y;
  char first[16], second[16], third[16];
  while (fgets(line, sizeof(line), file)) {
    if (sscanf(line, "%15s is at %d,%d", first, &x, &y) == 3) {
      if (!stringMapGetIndex(*map, first, NULL)) {
        if (!stringMapSetIndex(map, first, cols)) return false;
        ++cols;
      }
    } else if (sscanf(line, "%15s is %d,%d from %15s", first, &x, &y, second) == 4) {
      if (!stringMapGetIndex(*map, first, NULL)) {
        if (!stringMapSetIndex(map, first, cols)) return false;
        ++cols;
      }
      if (!stringMapGetIndex(*map, second, NULL)) {
        if (!stringMapSetIndex(map, second, cols)) return false;
        ++cols;
      }
    } else if (sscanf(line, "%15s is between %15s and %15s", first, second, third) == 3) {
      if (!stringMapGetIndex(*map, first, NULL)) {
        if (!stringMapSetIndex(map, first, cols)) return false;
        ++cols;
      }
      if (!stringMapGetIndex(*map, second, NULL)) {
        if (!stringMapSetIndex(map, second, cols)) return false;
        ++cols;
      }
      if (!stringMapGetIndex(*map, third, NULL)) {
        if (!stringMapSetIndex(map, third, cols)) return false;
        ++cols;
      }
    }
    ++rows;
  }
  rewind(file);

  int width = cols + 2; // actual width of the matrix with bx and by
  Matrix m = {
    .rows = rows, .cols = cols, .width = width,
    .data = calloc(rows * (cols + 2), sizeof *m.data)
  };
  if (!m.data) goto fail;

  int row = 0;
  while (fgets(line, sizeof(line), file)) {
    if (sscanf(line, "%15s is at %d,%d", first, &x, &y) == 3) {
      size_t i;
      if (!stringMapGetIndex(*map, first, &i)) goto fail;
      m.data[i + row * width] += 1;
      m.data[width - 2 + row * width] += x; // bx
      m.data[width - 1 + row * width] += y; // by
    } else if (sscanf(line, "%15s is %d,%d from %15s", first, &x, &y, second) == 4) {
      size_t i1, i2;
      if (!stringMapGetIndex(*map, first, &i1) || !stringMapGetIndex(*map, second, &i2)) goto fail;
      m.data[i1 + row * width] += 1;
      m.data[i2 + row * width] += -1;
      m.data[width - 2 + row * width] += x; // bx
      m.data[width - 1 + row * width] += y; // by
    } else if (sscanf(line, "%15s is between %15s and %15s", first, second, third) == 3) {
      size_t i1, i2, i3;
      if (!stringMapGetIndex(*map, first, &i1) || !stringMapGetIndex(*map, second, &i2) ||
          !stringMapGetIndex(*map, third, &i3)) goto fail;
      m.data[i1 + row * width] += -2;
      m.data[i2 + row * width] += 1;
      m.data[i3 + row * width] += 1;
    }
    ++row;
  }
  *out = m;
  return !ferror(file);

fail:
  free(m.data);
  return false;
} // readFile

void gaussJordan(Matrix m, Coord coords[]) {
  const double eps = 1e-10;
  double (*a)[m.width] = (void *)m.data;
  int rank = 0;
  for (int col = 0; col < m.cols && rank < m.rows; ++col) {
    int pivot = rank;
    for (int i = rank + 1; i < m.rows; ++i)
      if (fabs(a[i][col]) > fabs(a[pivot][col])) pivot = i;
    double divisor = a[pivot][col];
    if (fabs(divisor) < eps) continue;

    for (int j = col; j < m.width; ++j) {
      double value = a[pivot][j];
      a[pivot][j] = a[rank][j];
      a[rank][j] = value / divisor;
    }
    for (int i = 0; i < m.rows; ++i) {
      double factor = a[i][col];
      if (i == rank || fabs(factor) < eps) continue;
      for (int j = col; j < m.width; ++j)
        a[i][j] -= factor * a[rank][j];
    }
    ++rank;
  }

  // A row with one variable gives that location's coordinates.
  for (int i = 0; i < m.cols; ++i)
    coords[i] = (Coord){NAN, NAN};
  for (int i = 0; i < rank; ++i) {
    int col = 0;
    while (fabs(a[i][col]) < eps) ++col;
    int j = col + 1;
    while (j < m.cols && fabs(a[i][j]) < eps) ++j;
    if (j == m.cols)
      coords[col] = (Coord){a[i][m.cols] + 0.0, a[i][m.cols + 1] + 0.0};
  }
} // gaussJordan

