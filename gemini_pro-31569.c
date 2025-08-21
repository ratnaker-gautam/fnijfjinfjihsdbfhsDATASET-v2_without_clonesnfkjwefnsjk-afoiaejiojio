//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: irregular
#include <stdio.h>
#define min(a,b) ((a) < (b) ? (a) : (b))

typedef struct {
  char *word;
  int len;
} Word;

int lev(Word w1, Word w2) {
  int i, j, c;
  int cw, cd, ci, w1len, w2len;
  w1len = w1.len;
  w2len = w2.len;
  int matrix[w1len+1][w2len+1];
  int insc[w1len+1][w2len+1];
  int delc[w1len+1][w2len+1];
  int repc[w1len+1][w2len+1];
  matrix[0][0] = 0;
  for (i = 1; i <= w1len; i++) {
    matrix[i][0] = i;
    insc[i][0] = 0;
    delc[i][0] = 1;
    repc[i][0] = 1;
  }
  for (j = 1; j <= w2len; j++) {
    matrix[0][j] = j;
    insc[0][j] = 1;
    delc[0][j] = 0;
    repc[0][j] = 1;
  }
  for (i = 1; i <= w1len; i++) {
    for (j = 1; j <= w2len; j++) {
      c = w1.word[i-1] == w2.word[j-1] ? 0 : 1;
      cw = matrix[i-1][j] + 1;
      cd = matrix[i][j-1] + 1;
      ci = matrix[i-1][j-1] + c;
      matrix[i][j] = min(min(cw, cd), ci);
      insc[i][j] = cw;
      delc[i][j] = cd;
      repc[i][j] = ci;
    }
  }
  return matrix[w1len][w2len];
}

int main() {
  Word w1, w2;
  w1.word = "hello";
  w1.len = 5;
  w2.word = "jello";
  w2.len = 5;
  printf("The Levenshtein distance between \"%s\" and \"%s\" is %d\n", w1.word, w2.word, lev(w1, w2));
  return 0;
}