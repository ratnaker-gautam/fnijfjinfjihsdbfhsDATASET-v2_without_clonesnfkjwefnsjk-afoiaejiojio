//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

void parse_c_syntax(char *source) {
  int state = 0;
  int i = 0;
  char current_token[100];
  char previous_token[100];

  while (source[i] != '\0') {
    switch (state) {
      case 0:
        if (source[i] == '{' || source[i] == '}') {
          state = 1;
          previous_token[0] = source[i];
        } else if (source[i] == ')') {
          state = 2;
          previous_token[0] = source[i];
        } else if (source[i] == '"') {
          state = 3;
          previous_token[0] = source[i];
        } else if (source[i] == ' ') {
          state = 4;
          previous_token[0] = source[i];
        } else {
          state = 5;
          current_token[0] = source[i];
        }
        break;
      case 1:
        if (source[i] == '}') {
          state = 0;
          printf("Token: %s\n", previous_token);
        } else {
          state = 1;
          previous_token[0] = source[i];
        }
        break;
      case 2:
        if (source[i] == ')') {
          state = 0;
          printf("Token: %s\n", previous_token);
        } else {
          state = 2;
          previous_token[0] = source[i];
        }
        break;
      case 3:
        if (source[i] == '"') {
          state = 0;
          printf("Token: %s\n", previous_token);
        } else {
          state = 3;
          previous_token[0] = source[i];
        }
        break;
      case 4:
        state = 0;
        printf("Token: %s\n", previous_token);
        break;
      case 5:
        printf("Error: Invalid syntax\n");
        exit(1);
    }

    i++;
  }

  printf("End of source code\n");
}

int main() {
  char source[] = "int main() { return 0; }";
  parse_c_syntax(source);

  return 0;
}