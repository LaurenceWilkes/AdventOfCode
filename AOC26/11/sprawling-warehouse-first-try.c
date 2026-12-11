#include <stdio.h>
#include <stdlib.h>

#define MAX_STACK 256

/*
  Sprawling Warehouse
  (Tracking transformations)

  Part 1: Just perform the transformations as they are to the number 2026.
  For part 2: ranges? Inversion?

  Part 2: Following 2026 backwards counting for multiple paths.
  The method stores the operations the first time round and then just stores
  possibilities on a simple ping-pong queue.

  FAILURE!
  Storing all the possible values is unfeasible for some reason.
*/

int main(void) {

  FILE *file = fopen("input.txt", "r");
  if (!file) return 1;

  long long value = 2026;

  char line[64];
  long long disp = -1LL;
  long long bd = -1LL;
  char c = '<';

  int typeStack[MAX_STACK];
  long long dispStack[MAX_STACK];
  long long bdStack[MAX_STACK];
  char cStack[MAX_STACK];
  int sS = 0;

  while (fgets(line, sizeof(line), file)) {
    if (sS == MAX_STACK) { fprintf(stderr, "Stack too small"); break; }
    if (sscanf(line, "acc = acc + %lld if acc %c %lld", &disp, &c, &bd) == 3) {
      long long mod = c == '>' ? -1LL : 1LL;
      if (mod * value < mod * bd) value += disp;
      typeStack[sS] = 1;
    } else if (sscanf(line, "acc = acc + %lld", &disp) == 1) {
      value += disp;
      typeStack[sS] = 2;
    } else if (sscanf(line, "acc = %lld - acc if acc %c %lld", &disp, &c, &bd) == 3) {
      long long mod = c == '>' ? -1LL : 1LL;
      if (mod * value < mod * bd) value = disp - value;
      typeStack[sS] = 3;
    } else if (sscanf(line, "acc = %lld - acc", &disp) == 1) {
      value = disp - value;
      typeStack[sS] = 4;
    } else {
      fprintf(stderr, "Unrecognised line");
    }
    dispStack[sS] = disp;
    bdStack[sS] = bd;
    cStack[sS] = c;
    ++sS;
  }

  fclose(file);

  printf("Part One: %lld\n", value);

  int queueSize = 2048;
  long long *cur = malloc(queueSize * sizeof *cur);
  long long *next = malloc(queueSize * sizeof *next);
  int curSize = 1;
  cur[0] = 2026;
  int nextSize = 0;

  while (sS-- > 0) {
    if (typeStack[sS] % 2 == 0) {
      for (int i = 0; i < curSize; ++i)
        cur[i] = (typeStack[sS] - 3) * (dispStack[sS] - cur[i]);
      continue;
    }
    for (int i = 0; i < curSize; ++i) {
      if (nextSize > queueSize - 2) {
        queueSize *= 2;
        long long *tempQueueCur = realloc(cur, queueSize * sizeof *cur);
        if (!tempQueueCur) goto fail;
        cur = tempQueueCur;
        long long *tempQueueNext = realloc(next, queueSize * sizeof *next);
        if (!tempQueueNext) goto fail;
        next = tempQueueNext;
        printf("queueSize: %d, line: %d\n", queueSize, sS);
      }
      long long value = cur[i];
      long long mod = cStack[sS] == '>' ? -1LL : 1LL;
      if (mod * value >= mod * bdStack[sS]) next[nextSize++] = value;
      long long other = (typeStack[sS] - 2) * (dispStack[sS] - value);
      if (mod * other < mod * bdStack[sS]) next[nextSize++] = other;
    }
    long long *tmp = cur;
    cur = next;
    next = tmp;
    curSize = nextSize;
    nextSize = 0;
  }

  printf("Part Two: %d\n", curSize);

  return 0;

fail:
  free(cur);
  free(next);
  return 1;
} // main

