//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: invasive
#include <stdio.h>
#include <string.h>

void yyparse() {
  char *input = "int a = 10; float b = 3.14;";
  char *p = input;
  int state = 0;
  int i = 0;

  while (*p) {
    switch (state) {
      case 0:
        if (*p == 'i') {
          state = 1;
          i = 1;
        } else if (*p == 'f') {
          state = 2;
          i = 1;
        } else if (*p == ' ') {
          state = 0;
          i = 0;
        } else {
          printf("Error\n");
          return;
        }
        break;
      case 1:
        if (*p == 'n') {
          state = 3;
          i = 2;
        } else if (*p == ';') {
          state = 0;
          i = 0;
        } else {
          printf("Error\n");
          return;
        }
        break;
      case 2:
        if (*p == 'o') {
          state = 4;
          i = 2;
        } else if (*p == ';') {
          state = 0;
          i = 0;
        } else {
          printf("Error\n");
          return;
        }
        break;
      case 3:
        if (*p == 'n') {
          state = 5;
          i = 3;
        } else if (*p == ';') {
          state = 0;
          i = 0;
        } else {
          printf("Error\n");
          return;
        }
        break;
      case 4:
        if (*p == 'o') {
          state = 6;
          i = 3;
        } else if (*p == ';') {
          state = 0;
          i = 0;
        } else {
          printf("Error\n");
          return;
        }
        break;
      case 5:
        if (*p == ';') {
          state = 0;
          i = 0;
        } else {
          printf("Error\n");
          return;
        }
        break;
      case 6:
        if (*p == ';') {
          state = 0;
          i = 0;
        } else {
          printf("Error\n");
          return;
        }
        break;
    }
    p++;
  }

  printf("Parsing complete\n");
}

int main() {
  yyparse();
  return 0;
}