#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/*
  Peaceful Parlor
  (Logic)

  Part 1: simple graph logic problem, only needed to get confused about the
  best way to represent things.

  Part 2: Block connections that would close a loop before it covers the board.
*/

#define ARR_MAX 19600

void getArray(FILE *file, int *rows, int *cols, char *arr);
void populateArray(char *arr, int rows, int cols, bool blocked[][4]);
bool computeBlocks(const char *arr, int rows, int cols, bool blocked[][4]);
long long scoreArray(char *arr, int rows, int cols);

int main(void) {
  FILE *file = fopen("input.txt", "r");
  if (!file) return 1;
  int rows, cols;
  char arr[ARR_MAX]; // max size 140 x 140
  bool blocked[ARR_MAX][4] = { false };
  getArray(file, &rows, &cols, arr);
  fclose(file);

  populateArray(arr, rows, cols, blocked);

  long long time = scoreArray(arr, rows, cols);

  printf("Part One: %lld\n", time);

  while (computeBlocks(arr, rows, cols, blocked)) {
    populateArray(arr, rows, cols, blocked);
  }

  time = scoreArray(arr, rows, cols);

  printf("Part Two: %lld\n", time);

  return 0;
} // main

void getArray(FILE *file, int *rows, int *cols, char *arr) {
  int ch;
  int idx = 0;
  int c = 0;
  *cols = *rows = 0;
  while ((ch = fgetc(file)) != EOF) {
    if (ch == '\r') continue;
    if (ch == '\n') {
      ++*rows;
      *cols = c;
      c = 0;
      continue;
    }
    if (idx >= ARR_MAX) return;
    arr[idx++] = (char)ch;
    ++c;
  }
  if (c > 0) {
    ++*rows;
    *cols = c;
  }
}

static const int adjacent[256] = {
  [(int)'#'] = 0,  // b0000
  [(int)'|'] = 10, // b1010
  [(int)'-'] = 5,  // b0101
  [(int)'F'] = 6,  // b0110
  [(int)'7'] = 3,  // b0011
  [(int)'L'] = 12, // b1100
  [(int)'J'] = 9,  // b1001
};

static const char outChar[16] = {
  [10] = '|',
  [5]  = '-',
  [6]  = 'F',
  [3]  = '7',
  [12] = 'L',
  [9]  = 'J',
};

static const int dirs[4] = { 8, 4, 2, 1 }; // N, E, S, W
static const int dx[4] = { 0, 1, 0, -1 };
static const int dy[4] = { -1, 0, 1, 0 };

static unsigned char gVal(int i, int j, const char *arr, int rows, int cols) {
  if (i < 0 || j < 0 || i >= cols || j >= rows) return '#';
  return (unsigned char)arr[i + cols * j];
}

void populateArray(char *arr, int rows, int cols, bool blocked[][4]) {
  bool changed = true;
  while (changed) {
    changed = false;
    for (int j = 0; j < rows; ++j) {
      for (int i = 0; i < cols; ++i) {
        int id = i + cols * j;
        if (arr[id] != '.') continue;
        int adjacentVal = 0;
        int possible = 0;
        for (int d = 0; d < 4; ++d) {
          unsigned char neighbor = gVal(i + dx[d], j + dy[d], arr, rows, cols);
          int opposite = (d + 2) % 4;
          int pointsBack = adjacent[neighbor] & dirs[opposite];
          assert(!pointsBack || !blocked[id][d]);
          if (pointsBack) adjacentVal |= dirs[d];
          if (pointsBack || (neighbor == '.' && !blocked[id][d]))
            possible |= dirs[d];
        }
        char shape = outChar[adjacentVal];
        if (!shape) shape = outChar[possible];
        if (shape) {
          arr[id] = shape;
          changed = true;
        }
      }
    }
  }
}

bool computeBlocks(const char *arr, int rows, int cols, bool blocked[][4]) {
  int traceCount = 0;
  for (int id = 0; id < rows * cols; ++id)
    traceCount += arr[id] != '#';

  bool walked[ARR_MAX] = { false };
  bool changed = false;
  for (int start = 0; start < rows * cols; ++start) {
    if (arr[start] != '.' || walked[start]) continue;
    int startX = start % cols, startY = start / cols;

    // After populateArray, a dot can have at most one confirmed connection.
    int d;
    for (d = 0; d < 4; ++d) {
      unsigned char neighbor = gVal(startX + dx[d], startY + dy[d], arr, rows, cols);
      if (adjacent[neighbor] & dirs[(d + 2) % 4]) break;
    }
    if (d == 4) continue;

    int x = startX, y = startY, length = 1;
    unsigned char tile;
    while (true) {
      x += dx[d];
      y += dy[d];
      ++length;
      tile = gVal(x, y, arr, rows, cols);
      int back = dirs[(d + 2) % 4];
      if (tile == '.') break;

      int onward = adjacent[tile] & ~back;
      d = 0;
      while (!(onward & dirs[d])) ++d;
    }

    int end = x + cols * y;
    walked[end] = true; // Skip the same path in reverse.
    if (length >= traceCount) continue; // This would be a success.
    for (d = 0; d < 4; ++d) {
      if (!(startX + dx[d] == x && startY + dy[d] == y) || blocked[start][d])
        continue;
      blocked[start][d] = true;
      blocked[end][(d + 2) % 4] = true;
      changed = true;
    }
  }
  return changed;
}


static const int printTime[16] = {
  [10] = 2,
  [5]  = 3,
  [6]  = 5,
  [3]  = 7,
  [12] = 11,
  [9]  = 13,
};

long long scoreArray(char *arr, int rows, int cols) {
  long long total = 0;
  for (int j = 0; j < rows; ++j) {
    for (int i = 0; i < cols; ++i) {
      unsigned char tile = gVal(i, j, arr, rows, cols);
      int baseTime = printTime[adjacent[tile]];
      total += baseTime * (1 + j + 1000LL * i);
    }
  }
  return total;
}
