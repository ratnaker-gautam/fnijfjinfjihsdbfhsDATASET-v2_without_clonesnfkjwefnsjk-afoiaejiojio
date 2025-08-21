//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_c_syntax(char *source) {
  int state = 0;
  char current_symbol = '\0';
  char previous_symbol = '\0';
  int brackets_depth = 0;

  for (int i = 0; source[i] != '\0'; i++) {
    switch (state) {
      case 0:
        if (source[i] == '{' || source[i] == '(' || source[i] == '[') {
          state = 1;
          current_symbol = source[i];
          brackets_depth++;
        } else if (source[i] == '}' || source[i] == ')') {
          state = 2;
          previous_symbol = source[i];
        } else if (source[i] == ')') {
          state = 3;
          previous_symbol = source[i];
        } else if (source[i] == '}') {
          state = 4;
          previous_symbol = source[i];
        } else {
          state = 0;
        }
        break;
      case 1:
        if (source[i] == '}') {
          state = 0;
          brackets_depth--;
        } else {
          state = 1;
          current_symbol = source[i];
          brackets_depth++;
        }
        break;
      case 2:
        if (source[i] == ')') {
          state = 0;
          brackets_depth--;
        } else {
          state = 2;
          current_symbol = source[i];
          brackets_depth++;
        }
        break;
      case 3:
        if (source[i] == '}') {
          state = 0;
          brackets_depth--;
        } else {
          state = 3;
          current_symbol = source[i];
          brackets_depth++;
        }
        break;
      case 4:
        if (source[i] == ')') {
          state = 0;
          brackets_depth--;
        } else {
          state = 4;
          current_symbol = source[i];
          brackets_depth++;
        }
        break;
    }
  }

  if (brackets_depth != 0) {
    printf("Syntax error: unbalanced brackets.\n");
  } else {
    printf("Syntax error: No syntax errors.\n");
  }
}

int main() {
  parse_c_syntax("int main() { return 0; }");
  parse_c_syntax("func(x) { return x; }");
  parse_c_syntax("if (a > b) {}");
  return 0;
}