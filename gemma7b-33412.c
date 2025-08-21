//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

int main() {
  char c;
  int state = 0;
  FILE *fp;

  fp = fopen("syntax.txt", "r");
  c = fgetc(fp);

  while (c != EOF) {
    switch (state) {
      case 0:
        if (c == '(') {
          state = 1;
        } else if (c == ')') {
          state = 2;
        } else if (c == ',') {
          state = 3;
        } else {
          state = 0;
        }
        break;
      case 1:
        if (c == ')') {
          state = 2;
        } else if (c == ',') {
          state = 3;
        } else {
          state = 1;
        }
        break;
      case 2:
        if (c == ',') {
          state = 3;
        } else {
          state = 0;
        }
        break;
      case 3:
        if (c == ')') {
          state = 0;
        } else {
          state = 3;
        }
        break;
    }

    c = fgetc(fp);
  }

  fclose(fp);

  return 0;
}