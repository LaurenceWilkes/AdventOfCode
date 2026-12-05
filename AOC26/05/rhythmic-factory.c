#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_NUM_LEN 16
#define OP_COUNT 9
#define SCREEN_SIZE 10000

typedef struct {
  char type;
  int a;
  int b;
} Op;

int readFile(FILE *file, Op *ops);
int performOp(const Op *op, int numeric, int *digits);

int main(void) {
  FILE *file = fopen("input.txt", "r");
  if (!file) return 1;
  Op ops[OP_COUNT];
  int opsLen = readFile(file, ops);
  fclose(file);

  int digits[MAX_NUM_LEN];
  bool seen[SCREEN_SIZE] = {false};
  seen[0] = true;
  int queueA[SCREEN_SIZE];
  queueA[0] = 0;
  int currentLength = 1;
  int queueB[SCREEN_SIZE];

  int *curQ = queueA;
  int *nexQ = queueB;

  int sum = 0;
  int threeSum = 0;
  bool isChanged = true;
  for (int layer = 0; isChanged; ++layer) {
    isChanged = false;
    int nextLength = 0;
    for (int i = 0; i < currentLength; ++i) {
      int c = curQ[i];
      for (int idx = 0; idx < opsLen; ++idx) {
        int n = performOp(&ops[idx], c, digits);
        if (n >= SCREEN_SIZE || n < 0) continue;
        if (!seen[n]) {
          isChanged = true;
          seen[n] = true;
          nexQ[nextLength++] = n;
          sum += n;
        }
      }
    }
    int *tmpQ = curQ; curQ = nexQ; nexQ = tmpQ;
    currentLength = nextLength;
    if (layer < 3) threeSum = sum;
  }

  printf("Part One: %d\n", threeSum);

  printf("Part Two: %d\n", sum);

  return 0;
} // main


int getNumeric(const int *digits, int len) {
  int out = 0;
  int fact = 1;
  for (int i = len - 1; i >= 0; --i) {
    out += fact * digits[i];
    fact *= 10;
  }
  return out;
}

int getDigits(int numeric, int *digits) {
  int len = 0;
  int n = numeric;
  do { n /= 10; ++len; } while (n > 0);
  if (len > MAX_NUM_LEN) {
    perror("MAX_NUM_LEN exceeded");
    return -1;
  }
  n = numeric;
  for (int i = len - 1; i >= 0; --i) {
    digits[i] = n % 10;
    n /= 10;
  }
  return len;
}

int repl(int a, int b, int numeric, int *digits) {
  int len = getDigits(numeric, digits);
  for (int i = 0; i < len; ++i) {
    if (digits[i] == a) digits[i] = b;
  }
  return getNumeric(digits, len);
} // repl

int oct(int numeric, int *digits) {
  int n = numeric;
  int newLen = 0;
  while (n > 0) { n /= 8; ++newLen; }
  if (newLen > MAX_NUM_LEN) {
    perror("MAX_NUM_LEN exceeded");
    return -1;
  }
  for (int i = newLen - 1; i >= 0; --i) {
    digits[i] = numeric % 8;
    numeric /= 8;
  }
  return getNumeric(digits, newLen);
} // oct

int readFile(FILE *file, Op *ops) {
  int ch;
  int idx = 0;
  while ((ch = fgetc(file)) != EOF) {
    if (ch == '[') {
      ops[idx] = (Op){.type = 'a', .a = -1, .b = -1};
    }
    else if (ch == ']') {
      ++idx;
      if (idx == OP_COUNT) return idx;
    }
    else if (ch == '*') { ops[idx].type = '*'; }
    else if (ch == 'b') { ops[idx].type = 'b'; }
    else if (ch == '-') { ops[idx].type = '-'; }
    else if (ch == '/') { ops[idx].type = '/'; }
    else if (ch == 'o') { ops[idx].type = 'o'; }
    else if (isdigit((unsigned char) ch)) {
      if (ops[idx].a < 0) { ops[idx].a = (int) ch - '0'; }
      else { ops[idx].b = (int) ch - '0'; }
    }
  }
  return idx;
} // readFile

int performOp(const Op *op, int numeric, int *digits) {
  switch (op->type) {
    case 'a':
      return numeric * 10 + op->a;
    case '*':
      return numeric * op->a;
    case 'b':
      return numeric / 10;
    case '-':
      return repl(op->a, op->b, numeric, digits);
    case '/':
      return numeric / op->a;
    case 'o':
      return oct(numeric, digits);
    default:
      return -1;
  }
} // performOp
