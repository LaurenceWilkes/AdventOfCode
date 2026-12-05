#include <stdio.h>
#include <math.h>
#include <ctype.h>

#define NUM_SIZE 16
#define LAZY_SET_SIZE 2048
#define NO_OPS 9

typedef struct {
  int len = 1;
  int isNumeric = 1;
  int isDigits = 0;

  // private
  int digits[NUM_SIZE];
  int numeric = 0;
} Value;

void toZero(Value *v);
int *getNumeric(Value *v);
int **getDigits(Value *v);
void append(int a, Value *v);
void bksp(Value *v);
void mult(int a, Value *v);
void divi(int a, Value *v);
void repl(int a, int b, Value *v);
void oct(Value *v);

typedef struct {
  char type;
  int a = -1;
  int b = -1;
} Op;

Op *readFile(FILE *file);
void performOp(Op *op, Value *v);

int main() {
  FILE *file = fopen("input.txt", "r");
  if (!file) return 1;
  Op *ops = readFile(file);
  fclose(file);

  int set[LAZY_SET_SIZE];
  set[0] = 1;

  int sum = 1; // from no presses
  Value v;
  toVal(0, v);
  for (int i = 0; i < NO_OPS; ++i) {
    performOp(ops[i], v);
    for (int j = 0; j < NO_OPS; ++j) {
      performOp(ops[i], v)
      for (int k = 0; k < NO_OPS; ++k) {

      }
    }
  }

  return 0;
} // main


void toVal(int a, Value *v) {
  v->isDigits = 0;
  v->isNumeric = 1;
  v->numeric = a;
} // toZero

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
  if (newLen > NUM_SIZE) return NULL;
  n = v->numeric;
  for (int i = newLen - 1; i >= 0; --i) {
    v->digits[i] = n % 10;
    n /= 10;
  }
  v->len = newLen;
  v->isDigits = 1;
  return &(v->digits);
}

void append(int a, Value *v) {
  int **digits = getDigits(v);
  if (++(v->len) >= NUM_SIZE) return NULL;
  (*digits)[v->len] = a;
  v->isNumeric = 0;
} // append

void bksp(Value *v) {
  getDigits(v);
  --(v->len);
  v->isNumeric = 0;
} // bksp

void mult(int a, Value *v) {
  *getNumeric(v) *= a;
  v->isDigits = 0;
} // mult

void divi(int a, Value *v) {
  *getNumeric(v) /= a;
  v->isDigits = 0;
} // divi

void repl(int a, int b, Value *v) {
  int **digits = getDigits(v);
  for (int i = 0; i < v->len; ++i) {
    if ((*digits)[i] == a) (*digits)[i] = b;
  }
  v->isNumeric = 0;
} // repl

void oct(Value *v) {
  int *num = getNumeric(v);
  int **digits = getDigits(v);

  int n = *num;
  int newLen = 0;
  while (n > 0) { n /= 8; ++newLen; }
  if (newLen > NUM_SIZE) return NULL;
  int n = *num;
  for (int i = newLen - 1; i >= 0; --i) {
    (*digits)[i] = n % 8;
    n /= 8;
  }
  v->len = newLen;

  v->isNumeric = 0;
} // oct

Op *readFile(FILE *file) {
  int ch;
  Op cur;
  Op arr[NO_OPS];
  int idx = 0;
  while ((ch = fgetc(file)) != EOF) {
    if (ch == ']') {
      memcpy(arr[idx], cur, sizeof(Op));
      cur.a = -1;
    }
    else if (ch == '*') { cur.type = '*'; }
    else if (ch == 'b') { cur.type = 'b'; }
    else if (ch == '-') { cur.type = '-'; }
    else if (ch == '/') { cur.type = '/'; }
    else if (ch == 'o') { cur.type = 'o'; }
    else if (isdigit((unsigned char) ch)) {
      if (cur.a < 0) { cur.a = (int) ch - '0'; }
      else { cur.b = (int) ch - '0'; }
    }
  }
  return arr;
} // readFile

void performOp(Op *op, Value *v) {
  switch (op.type) {
    case '*':
      mult(op.a, v); return;
    case 'b':
      bksp(v); return;
    case '-':
      repl(op.a, op.b, v); return;
    case '/':
      divi(op.a, v); return;
    case 'o':
      oct(v); return;
    default:
      return;
  }
} // performOp
