//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

void parse_c_syntax(char* source) {
  int state = 0;
  char current_token[256];
  int token_length = 0;

  for (int i = 0; source[i] != '\0'; i++) {
    switch (state) {
      case 0:
        if (source[i] == '{' || source[i] == '(' || source[i] == '[') {
          state = 1;
          token_length = 0;
          current_token[token_length++] = source[i];
        } else if (source[i] == ' ') {
          state = 2;
        } else {
          token_length = 0;
          current_token[token_length++] = source[i];
          printf("Token: %s\n", current_token);
          state = 0;
        }
        break;
      case 1:
        if (source[i] == '}' || source[i] == ')') {
          state = 0;
          current_token[token_length++] = source[i];
          printf("Token: %s\n", current_token);
        } else {
          token_length = 0;
          current_token[token_length++] = source[i];
        }
        break;
      case 2:
        if (source[i] == '{' || source[i] == '(' || source[i] == '[') {
          state = 1;
          token_length = 0;
          current_token[token_length++] = source[i];
        } else if (source[i] == ' ') {
          state = 0;
        } else {
          token_length = 0;
          current_token[token_length++] = source[i];
          printf("Token: %s\n", current_token);
          state = 0;
        }
        break;
    }
  }

  if (state == 1) {
    printf("Error: Missing closing parenthesis or brace.\n");
  }
}

int main() {
  char* source = "int a = 5;";
  parse_c_syntax(source);

  return 0;
}