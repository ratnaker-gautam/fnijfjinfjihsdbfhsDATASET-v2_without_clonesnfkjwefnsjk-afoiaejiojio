//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: detailed
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];
  int i = 0;
  char c;

  printf("Enter C Syntax: ");
  while ((c = getchar()) != '\n') {
    buffer[i++] = c;
  }

  buffer[i] = '\0';

  // Parse the C Syntax
  int state = 0;
  int inComment = 0;
  for (i = 0; buffer[i] != '\0'; i++) {
    switch (state) {
      case 0:
        if (buffer[i] == '/') {
          state = 1;
        } else if (buffer[i] == '{') {
          state = 2;
        } else if (buffer[i] == '(') {
          state = 3;
        } else {
          state = 4;
        }
        break;
      case 1:
        if (buffer[i] == '*') {
          state = 0;
          inComment = 1;
        }
        break;
      case 2:
        if (buffer[i] == '}') {
          state = 0;
        }
        break;
      case 3:
        if (buffer[i] == ')') {
          state = 0;
        }
        break;
      case 4:
        if (buffer[i] == ';') {
          state = 0;
        }
        break;
    }

    if (!inComment) {
      printf("%c ", buffer[i]);
    }
  }

  printf("\n");

  return 0;
}