//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void parse_c_syntax(char *source) {
  int i = 0;
  char current_symbol = '\0';
  char previous_symbol = '\0';
  char identifier[256] = {0};
  char keyword[256] = {0};
  int state = 0;

  for (i = 0; source[i] != '\0'; i++) {
    switch (state) {
      case 0:
        if (source[i] == '{' || source[i] == '}' || source[i] == ';' || source[i] == '}' || source[i] == ')') {
          previous_symbol = source[i];
          state = 1;
        } else if (source[i] == ' ' || source[i] == '\t') {
          state = 2;
        } else if (source[i] == '_') {
          state = 3;
        } else if (source[i] == '"') {
          state = 4;
        } else {
          identifier[i] = source[i];
        }
        break;
      case 1:
        if (source[i] == '}') {
          state = 0;
          printf("Identifier: %s\n", identifier);
        } else if (source[i] == ';') {
          state = 0;
          printf("Keyword: %s\n", keyword);
        } else {
          previous_symbol = source[i];
        }
        break;
      case 2:
        if (source[i] == ' ' || source[i] == '\t') {
          state = 0;
        } else {
          previous_symbol = source[i];
        }
        break;
      case 3:
        if (source[i] == ' ' || source[i] == '\t') {
          state = 0;
          printf("Identifier: %s\n", identifier);
        } else {
          previous_symbol = source[i];
        }
        break;
      case 4:
        if (source[i] == '"') {
          state = 0;
        } else {
          previous_symbol = source[i];
        }
        break;
    }
  }
}

int main() {
  char source[] = "int main() { printf(\"Hello, world!\"); }";
  parse_c_syntax(source);
  return 0;
}