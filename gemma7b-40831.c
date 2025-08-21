//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void parse_c_syntax(char *source) {
  int i = 0;
  char current_token[255];
  char previous_token[255];
  char state = 'S';

  while (source[i] != '\0') {
    switch (state) {
      case 'S':
        if (source[i] == '{' || source[i] == '(') {
          strcpy(previous_token, source);
          strcpy(current_token, source);
          state = 'A';
        } else if (source[i] == ')') {
          state = 'E';
        } else {
          state = 'R';
        }
        break;
      case 'A':
        if (source[i] == ')') {
          strcpy(previous_token, current_token);
          state = 'B';
        } else {
          strcpy(current_token, source);
        }
        break;
      case 'B':
        if (source[i] == '}') {
          state = 'C';
        } else {
          strcpy(current_token, source);
        }
        break;
      case 'C':
        if (source[i] == ';') {
          state = 'D';
        } else {
          strcpy(current_token, source);
        }
        break;
      case 'D':
        if (source[i] == '{') {
          state = 'A';
        } else {
          state = 'E';
        }
        break;
      case 'E':
        state = 'S';
        break;
      default:
        break;
    }
    i++;
  }

  if (state == 'E') {
    printf("Syntax error!\n");
  } else {
    printf("Syntax ok!\n");
  }
}

int main() {
  parse_c_syntax("int main() { return 0; }");
  parse_c_syntax("function foo() {}");
  parse_c_syntax("if (a > 5) {}");
  return 0;
}