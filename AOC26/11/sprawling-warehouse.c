#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

//max lines of the input
#define MAX_LINES 256
#define MAX_RANGES (2 * MAX_LINES + 2)

/*
  Sprawling Warehouse
  (Range manipulation)

  Part 1: Go through and track the value starting at 2026.
  Part 2: Track ranges of values with the same number of starting inputs.
  There can be at most 2 new ranges from each line so we go forwards and only
  need to track the couple of hundred ranges.
*/

typedef struct {
  long long start;
  long long end;
  long long mult;
} Range;

void transformRanges(Range *ranges, int *rangeCount, long long disp,
                     bool reflect, char c, long long bd);

int main(void) {
  FILE *file = fopen("input.txt", "r");
  if (!file) return 1;

  const long long target = 2026;
  long long value = target;
  int lineCount = 0;

  char line[64];
  Range ranges[MAX_RANGES];
  ranges[0] = (Range){LLONG_MIN, LLONG_MAX, 1};
  int rangeCount = 1;

  while (fgets(line, sizeof(line), file)) {
    long long disp, bd = 0;
    char c = '\0';
    bool reflect;
    if (sscanf(line, "acc = acc + %lld if acc %c %lld", &disp, &c, &bd) == 3) {
      reflect = false;
    } else if (sscanf(line, "acc = acc + %lld", &disp) == 1) {
      reflect = false;
      c = '\0';
    } else if (sscanf(line, "acc = %lld - acc if acc %c %lld", &disp, &c, &bd) == 3) {
      reflect = true;
    } else if (sscanf(line, "acc = %lld - acc", &disp) == 1) {
      reflect = true;
      c = '\0';
    } else {
      fprintf(stderr, "Unrecognised line\n");
      continue;
    }

    if (++lineCount > MAX_LINES) {
      fprintf(stderr, "Too many lines\n");
      goto fail;
    }

    if (c == '\0' || (c == '>' ? value > bd : value < bd)) {
      value = reflect ? disp - value : value + disp;
    }
    transformRanges(ranges, &rangeCount, disp, reflect, c, bd);
  }

  fclose(file);

  long long starts = 0;
  for (int i = 0; i < rangeCount; ++i) {
    if (ranges[i].start <= target && target <= ranges[i].end) {
      starts = ranges[i].mult;
      break;
    }
  }
  printf("Part One: %lld\n", value);
  printf("Part Two: %lld\n", starts);

  return 0;

fail:
  fclose(file);
  return 1;
} // main

bool reflectRange(Range *r, long long disp) {
  long long start = r->start;
  if (disp >= 0) {
    long long limit = disp - LLONG_MAX;
    if (r->end < limit) return false;
    r->start = disp - r->end;
    r->end = start < limit ? LLONG_MAX : disp - start;
  } else {
    long long limit = disp - LLONG_MIN;
    if (start > limit) return false;
    r->start = r->end > limit ? LLONG_MIN : disp - r->end;
    r->end = disp - start;
  }
  return true;
}

bool transRange(Range *r, long long disp) {
  if (disp > 0) {
    if (r->start > LLONG_MAX - disp) return false;
    if (r->end >= LLONG_MAX - disp) r->end = LLONG_MAX;
    else r->end += disp;
    r->start += disp;
  } else {
    if (r->end < LLONG_MIN - disp) return false;
    if (r->start <= LLONG_MIN - disp) r->start = LLONG_MIN;
    else r->start += disp;
    r->end += disp;
  }
  return true;
}

typedef struct {
  long long key;
  int index;
} RangeIndex;

static int compareRangeIndex(const void *lhs, const void *rhs) {
  const RangeIndex *left = lhs;
  const RangeIndex *right = rhs;

  if (left->key < right->key) return -1;
  if (left->key > right->key) return 1;
  return 0;
}

void separateRanges(Range *ranges, int *rangeCount) {
  Range newRanges[MAX_RANGES];
  int newRangeCount = 0;

  RangeIndex byStart[MAX_RANGES];
  RangeIndex byEnd[MAX_RANGES];

  for (int i = 0; i < *rangeCount; ++i) {
    byStart[i] = (RangeIndex){ranges[i].start, i};
    byEnd[i] = (RangeIndex){ranges[i].end, i};
  }

  qsort(byStart, *rangeCount, sizeof byStart[0], compareRangeIndex);
  qsort(byEnd, *rangeCount, sizeof byEnd[0], compareRangeIndex);

  long long prev = byStart[0].key;
  long long curMult = 0;
  int s = 0, e = 0;
  while (true) {
    bool hasStart = s < *rangeCount;
    bool hasEnd = e < *rangeCount && byEnd[e].key < LLONG_MAX;
    bool hasEvent = hasStart || hasEnd;
    long long pos = hasStart ? byStart[s].key : LLONG_MAX;
    if (hasEnd && byEnd[e].key < pos) pos = byEnd[e].key + 1;

    long long nextMult = curMult;
    while (e < *rangeCount && byEnd[e].key < pos) {
      nextMult -= ranges[byEnd[e++].index].mult;
    }
    while (s < *rangeCount && byStart[s].key == pos) {
      long long mult = ranges[byStart[s++].index].mult;
      if (mult > LLONG_MAX - nextMult) {
        fprintf(stderr, "Range multiplier too large\n");
        exit(EXIT_FAILURE);
      }
      nextMult += mult;
    }

    if (hasEvent && nextMult == curMult) continue;
    if (curMult > 0) {
      long long end = hasEvent ? pos - 1 : LLONG_MAX;
      newRanges[newRangeCount++] = (Range){prev, end, curMult};
    }
    if (!hasEvent) break;

    prev = pos;
    curMult = nextMult;
  }

  for (int i = 0; i < newRangeCount; ++i) ranges[i] = newRanges[i];
  *rangeCount = newRangeCount;
}

void transformRanges(Range *ranges, int *rangeCount, long long disp,
                     bool reflect, char c, long long bd) {
  Range nextRanges[MAX_RANGES];
  int nextCount = 0;

  for (int i = 0; i < *rangeCount; ++i) {
    Range r = ranges[i];
    if (c == '>' && r.start <= bd) {
      long long end = r.end < bd ? r.end : bd;
      nextRanges[nextCount++] = (Range){r.start, end, r.mult};
      if (r.end <= bd) continue;
      r.start = bd + 1;
    } else if (c != '\0' && c != '>' && r.end >= bd) {
      long long start = r.start > bd ? r.start : bd;
      nextRanges[nextCount++] = (Range){start, r.end, r.mult};
      if (r.start >= bd) continue;
      r.end = bd - 1;
    }

    if (reflect ? reflectRange(&r, disp) : transRange(&r, disp)) {
      nextRanges[nextCount++] = r;
    }
  }

  separateRanges(nextRanges, &nextCount);
  for (int i = 0; i < nextCount; ++i) ranges[i] = nextRanges[i];
  *rangeCount = nextCount;
}

