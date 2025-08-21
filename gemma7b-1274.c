//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

void parse_c_syntax(char *buffer) {
  int i = 0, state = 0;
  char current_symbol = '\0';
  char previous_symbol = '\0';

  while (buffer[i] != '\0') {
    switch (state) {
      case 0:
        if (buffer[i] == '{' || buffer[i] == '(') {
          state = 1;
          current_symbol = buffer[i];
        } else if (buffer[i] == '}') {
          state = 0;
          printf("Found closing bracket for symbol: %c\n", previous_symbol);
        } else if (buffer[i] == '"') {
          state = 2;
          current_symbol = '"';
        } else {
          state = 0;
        }
        break;

      case 1:
        if (buffer[i] == '}') {
          state = 0;
          previous_symbol = current_symbol;
        } else if (buffer[i] == ')') {
          state = 0;
          previous_symbol = current_symbol;
        } else {
          state = 1;
          current_symbol = buffer[i];
        }
        break;

      case 2:
        if (buffer[i] == '"') {
          state = 0;
          previous_symbol = current_symbol;
        } else {
          state = 2;
          current_symbol = buffer[i];
        }
        break;
    }

    i++;
  }

  if (state == 1) {
    printf("Error: Missing closing bracket for symbol: %c\n", current_symbol);
  }
}

int main() {
  char buffer[MAX_BUFFER_SIZE] = "int main() { return 0; }";
  parse_c_syntax(buffer);

  return 0;
}