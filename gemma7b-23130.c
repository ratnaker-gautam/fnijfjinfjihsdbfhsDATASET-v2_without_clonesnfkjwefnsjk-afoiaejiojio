//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

void parse_c_syntax(char *source) {
  int i = 0;
  char current_token[100];
  char state = 'S';

  while (source[i] != '\0') {
    switch (state) {
      case 'S':
        if (source[i] == '{' || source[i] == '}') {
          state = 'T';
          strcpy(current_token, "");
        } else if (source[i] == ';') {
          state = 'E';
          strcpy(current_token, "");
        } else {
          strcpy(current_token, &source[i]);
          state = 'M';
        }
        break;
      case 'T':
        if (source[i] == '}') {
          state = 'S';
          printf("Token: %s\n", current_token);
        } else {
          strcat(current_token, &source[i]);
        }
        break;
      case 'E':
        state = 'S';
        printf("Token: %s\n", current_token);
        break;
      case 'M':
        if (source[i] == ' ') {
          state = 'S';
          printf("Token: %s\n", current_token);
        } else {
          strcat(current_token, &source[i]);
        }
        break;
    }
    i++;
  }

  switch (state) {
    case 'S':
      printf("Syntax error: missing closing brace or semicolon.\n");
      break;
    case 'T':
      printf("Syntax error: missing closing brace.\n");
      break;
    case 'E':
      printf("Syntax error: unexpected end of file.\n");
      break;
  }
}

int main() {
  char source[] = "{int a = 10; float b = 3.14;}";
  parse_c_syntax(source);

  return 0;
}