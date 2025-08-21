//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

void parse_c_syntax(char *buffer) {
  int i = 0;
  char current_state = 'S';
  char previous_state = 'N';

  for (i = 0; buffer[i] != '\0'; i++) {
    switch (current_state) {
      case 'S':
        if (buffer[i] == '{' || buffer[i] == '(' || buffer[i] == '[') {
          previous_state = current_state;
          current_state = 'B';
        } else if (buffer[i] == ')') {
          current_state = 'E';
        } else if (buffer[i] == ';') {
          current_state = 'F';
        } else {
          current_state = 'S';
        }
        break;
      case 'B':
        if (buffer[i] == '}') {
          current_state = previous_state;
        } else if (buffer[i] == ')') {
          current_state = 'E';
        } else {
          current_state = 'B';
        }
        break;
      case 'E':
        if (buffer[i] == ')') {
          current_state = 'S';
        } else {
          current_state = 'E';
        }
        break;
      case 'F':
        if (buffer[i] == '}') {
          current_state = 'S';
        } else {
          current_state = 'F';
        }
        break;
    }
  }

  if (current_state == 'S') {
    printf("Syntax error!\n");
  } else {
    printf("Syntax OK.\n");
  }
}

int main() {
  char buffer[MAX_BUFFER_SIZE];

  printf("Enter C syntax: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  parse_c_syntax(buffer);

  return 0;
}