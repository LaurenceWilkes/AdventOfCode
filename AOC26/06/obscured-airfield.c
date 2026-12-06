#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ID1X 47
#define ID1Y 30
#define ID2X 29
#define ID2Y 59
#define ID3X 56
#define ID3Y 35


/*
   Graph problem
   - The graph provided can be represented any direction or orientation.
   - The only node that can have been queried about was the centre node.
   - Part 2 utilises this by giving explicit locations for specific points.

   Part 1:
   Identify the graph with coordinates (i, j) \in \{0, ..., l-1\}^2.
   Centre is at (l/2, l/2).
   - Start off by building a "map" from each node to all of its neighbours.
   - Find a corner (with 2 neighbours).
   - Choose a neighbour and extend to the other corner along the x-axis.
   - Build the graph line by line.
*/

typedef struct {
  int n;   // There are n nodes
  int l;   // = \sqrt(n);
  int maxId;
  int *nb; // four neighbour slots per node ID
} Graph;

Graph readFile(FILE *file);
int *createGrid(Graph *g);
int atNode(int *grid, int i, int j); // more required than this...

int main() {
  FILE *file = fopen("input.txt", "r");
  if (!file) return 1;
  Graph g = readFile(file);
  fclose(file);
  if (!g.nb) return 1;

  int *grid = createGrid(&g);
  free(g.nb);
  if (!grid) return 1;

  printf("Part One: %d\n", grid[g.l / 2 + (g.l / 2) * g.l]);

  // locs of 1, 2, 3, 2026
  int x[4] = {0}, y[4] = {0};
  for (int i = 0; i < g.n; ++i) {
    int id = grid[i];
    int j;
    if (id == 2026) j = 3;
    else if (id >= 1 && id <= 3) j = id - 1;
    else continue;
    x[j] = i % g.l;
    y[j] = i / g.l;
  }

  free(grid);

  // Express the offset from 1 to 2026 using the offsets to 2 and 3
  int ax = x[1] - x[0], ay = y[1] - y[0];
  int bx = x[2] - x[0], by = y[2] - y[0];
  int sx = x[3] - x[0], sy = y[3] - y[0];

  // Solve linear system for l a + m b = s
  /*
     /ax bx\ |l|  _  |sx|
     \ay by/ |m|  -  |sy|

     inv:
     1 / by -bx\
     d \-ay  ax/
  */

  double det = ax * by - bx * ay;
  double l = (by * sx - bx * sy) / det;
  double m = (-ay * sx + ax * sy) / det;

  int ox = round(ID1X + (ID2X - ID1X) * l + (ID3X - ID1X) * m);
  int oy = round(ID1Y + (ID2Y - ID1Y) * l + (ID3Y - ID1Y) * m);
  printf("Part Two: %d,%d\n", ox, oy);

  return 0;
} // main

int *createGrid(Graph *g) {
  int *grid = malloc(g->n * sizeof(int));
  if (!grid) return NULL;
  bool *seen = calloc(g->maxId + 1, sizeof(bool));
  if (!seen) goto fail;

  // Find corner
  int i;
  for (i = 1; i <= g->maxId; ++i) {
    if (g->nb[1 + i * 4] != -1 && g->nb[2 + i * 4] == -1) break;
  }
  if (i > g->maxId) goto fail;
  grid[0] = i;
  seen[i] = true;
  // Populate first row -- indexing: x + y * g->l;
  int prev = grid[0];
  for (int x = 1; x < g->l; ++x) {
    int a, j;
    for (j = 0; j < 4; ++j) {
      a = g->nb[j + prev * 4];
      if (a != -1 && !seen[a] && g->nb[3 + a * 4] == -1) break;
    }
    if (j == 4) goto fail;
    prev = a;
    grid[x] = a;
    seen[a] = true;
  }
  // Populate the rest
  int first = grid[0];
  for (int y = 1; y < g->l; ++y) {
    int a, j;
    for (j = 0; j < 4; ++j) {
      a = g->nb[j + first * 4];
      if (a != -1 && !seen[a] && g->nb[3 + a * 4] == -1) break;
    }
    if (j == 4) goto fail;
    first = a;
    grid[y * g->l] = first;
    seen[first] = true;
    prev = first;
    for (int x = 1; x < g->l; ++x ) {
      int adj = grid[x + (y - 1) * g->l];
      int b;
      for (int j = 0; j < 4; ++j) {
        for (int k = 0; k < 4; ++k) {
          int a = g->nb[j + prev * 4];
          b = g->nb[k + adj * 4];
          if (a == b && b != -1 && !seen[b]) goto doubleBreak;
        }
      }
      goto fail;
doubleBreak:
      prev = b;
      grid[x + y * g->l] = b;
      seen[b] = true;
    }
  }
  free(seen);
  return grid;

fail:
  free(seen);
  free(grid);
  return NULL;
}

Graph readFile(FILE *file) {
  char line[64];
  size_t size = 128;
  Graph g = {0};
  g.nb = malloc(size * sizeof(int));
  if (!g.nb) goto fail;
  for (size_t i = 0; i < size; ++i) g.nb[i] = -1;

  while (fgets(line, sizeof(line), file)) {
    int row, nb[4];
    int count = sscanf(line, "%d-%d,%d,%d,%d", &row,
                       &nb[0], &nb[1], &nb[2], &nb[3]);

    for (int i = 0; i < count - 1; ++i) {
      int cur = nb[i];
      size_t rowSlot = (size_t) row * 4;
      size_t curSlot = (size_t) cur * 4;
      if (rowSlot >= size || curSlot >= size) {
        size_t newSize = size * 2;
        while (rowSlot >= newSize || curSlot >= newSize) newSize *= 2;
        int *tmp = realloc(g.nb, newSize * sizeof(int));
        if (!tmp) goto fail;
        for (size_t j = size; j < newSize; ++j) tmp[j] = -1;
        g.nb = tmp;
        size = newSize;
      }

      while (g.nb[rowSlot] != -1) ++rowSlot;
      while (g.nb[curSlot] != -1) ++curSlot;
      g.nb[rowSlot] = cur;
      g.nb[curSlot] = row;
    }
  }
  if (ferror(file)) goto fail;

  int nodes = 0;
  for (size_t i = 0; i < size; i += 4) {
    if (g.nb[i] != -1) {
      ++nodes;
      g.maxId = (int)(i / 4);
    }
  }
  while (g.l * g.l < nodes) ++g.l;
  g.n = nodes;
  return g;

fail:
  free(g.nb);
  return (Graph){0};
} // readFile
