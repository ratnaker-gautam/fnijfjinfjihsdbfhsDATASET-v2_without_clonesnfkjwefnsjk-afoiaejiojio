//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: brave
#include <stdio.h>
#include <string.h>

void parse_c_syntax(char *source) {
  int i = 0;
  char current_state = 'S';
  char previous_state = 'N';

  while (source[i] != '\0') {
    switch (current_state) {
      case 'S':
        if (source[i] == '{' || source[i] == '(') {
          current_state = 'B';
          previous_state = 'S';
        } else if (source[i] == ')') {
          current_state = 'E';
          previous_state = 'S';
        } else if (source[i] == '"') {
          current_state = 'Q';
          previous_state = 'S';
        } else {
          current_state = 'S';
          previous_state = 'S';
        }
        break;
      case 'B':
        if (source[i] == '}') {
          current_state = 'E';
          previous_state = 'B';
        } else if (source[i] == ')') {
          current_state = 'E';
          previous_state = 'B';
        } else if (source[i] == '"') {
          current_state = 'Q';
          previous_state = 'B';
        } else {
          current_state = 'B';
          previous_state = 'B';
        }
        break;
      case 'E':
        if (source[i] == ';') {
          current_state = 'S';
          previous_state = 'E';
        } else {
          current_state = 'E';
          previous_state = 'E';
        }
        break;
      case 'Q':
        if (source[i] == '"') {
          current_state = 'S';
          previous_state = 'Q';
        } else {
          current_state = 'Q';
          previous_state = 'Q';
        }
        break;
    }

    i++;
  }

  if (current_state == 'E') {
    printf("Syntax error!\n");
  } else {
    printf("Syntax ok!\n");
  }
}

int main() {
  char source[] = "int main() { printf(\"Hello, world!\"); }";
  parse_c_syntax(source);

  return 0;
}