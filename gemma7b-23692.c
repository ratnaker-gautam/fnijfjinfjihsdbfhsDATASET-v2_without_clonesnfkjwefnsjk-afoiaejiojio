//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void parse_syntax(char *buffer) {
  int i = 0;
  int state = 0;
  char current_symbol = '\0';
  char previous_symbol = '\0';

  while (buffer[i] != '\0') {
    switch (state) {
      case 0:
        if (buffer[i] == '(') {
          state = 1;
          current_symbol = '(';
        } else if (buffer[i] == ')') {
          state = 3;
          current_symbol = ')';
        } else if (buffer[i] == '{' || buffer[i] == '}') {
          state = 2;
          current_symbol = buffer[i];
        }
        break;
      case 1:
        if (buffer[i] == ')') {
          state = 0;
          previous_symbol = ')';
        } else if (buffer[i] == '{' || buffer[i] == '}') {
          state = 2;
          current_symbol = buffer[i];
        }
        break;
      case 2:
        if (buffer[i] == '(') {
          state = 1;
          previous_symbol = '(';
        } else if (buffer[i] == ')') {
          state = 0;
          previous_symbol = ')';
        } else if (buffer[i] == '}') {
          state = 0;
          previous_symbol = '}';
        }
        break;
      case 3:
        if (buffer[i] == ')') {
          state = 0;
          previous_symbol = ')';
        } else if (buffer[i] == '{' || buffer[i] == '}') {
          state = 2;
          current_symbol = buffer[i];
        }
        break;
    }
    i++;
  }

  if (state != 0) {
    printf("Syntax error!\n");
  } else {
    printf("Syntax parsed successfully!\n");
  }
}

int main() {
  char buffer[MAX_BUFFER_SIZE];

  printf("Enter a C syntax expression: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  parse_syntax(buffer);

  return 0;
}