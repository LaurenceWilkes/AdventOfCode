#include <stdio.h>
#include <math.h>

#define INIT_SIZE 16

typedef struct {
  // public
  int len = 1;
  int size = INIT_SIZE;

  // private
  int numeric = 0;
  int *digits = malloc(INIT_SIZE * sizeof(int));
  int isNumeric = 1;
  int isDigits = 0;
} Value;

int *getNumeric(Value *v) {
  if (isNumeric) return &(v->numeric);
  int out = 0;
  int fact = 1;
  for (int i = len - 1; i >= 0; --i) {
    out += fact * digits[i];
    fact *= 10;
  }
  v->numeric = out;
  v->isNumeric = 1;
  return &(v->numeric);
}

int **getDigits(Value *v) {
  if (isDigits) return &(v->digits);
  int n = v->numeric;
  int newLen = 0;
  while (n > 0) { n /= 10; ++newLen; }
  if (v->size < newLen) {
    while (v->size < newLen) { v->size *= 2; }
    int *tmp = realloc(v->digits, v->size * sizeof(int));
    if (!tmp) { free(v->digits); return NULL; }
    v->digits = tmp;
  }
  n = v->numeric;
  for (int i = newLen - 1; i >= 0; --i) {
    v->digits[i] = n % 10;
    n /= 10;
  }
  v->len = newLen;
  return &(v->digits);
}

void appendA(int a, Value *v) {
  if (v->size < v->len + 1) {
    while (v->size < i) { v->size *= 2; }
    int *tmp = realloc(v->digits, v->size * sizeof(int));
    if (!tmp) { free(v->digits); return NULL; }
    v->digits = tmp;
  }

} // appendA
