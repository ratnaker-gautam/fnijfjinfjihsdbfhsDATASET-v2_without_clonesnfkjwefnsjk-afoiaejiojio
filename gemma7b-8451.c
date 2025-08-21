//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char buffer[1024];
  FILE *fp;
  fp = fopen("syntax.c", "r");
  fscanf(fp, "%s", buffer);
  fclose(fp);

  if (strlen(buffer) > 0) {
    Syntax_Parse(buffer);
  } else {
    printf("Error: File is empty.\n");
  }

  return 0;
}

void Syntax_Parse(char *buffer) {
  int i = 0;
  int state = 0;
  char current_token[1024];

  while (buffer[i] != '\0') {
    switch (state) {
      case 0:
        if (buffer[i] == '{' || buffer[i] == '(') {
          state = 1;
          strcpy(current_token, buffer[i]);
        } else if (buffer[i] == '"') {
          state = 2;
          strcpy(current_token, buffer[i]);
        } else if (buffer[i] == ' ') {
          state = 0;
          printf("Token: %s\n", current_token);
        } else {
          state = 0;
          printf("Error: Unexpected character.\n");
        }
        break;
      case 1:
        if (buffer[i] == '}' || buffer[i] == ')') {
          state = 0;
          printf("Token: %s\n", current_token);
        } else {
          state = 1;
          strcat(current_token, buffer[i]);
        }
        break;
      case 2:
        if (buffer[i] == '"') {
          state = 0;
          printf("Token: %s\n", current_token);
        } else {
          state = 2;
          strcat(current_token, buffer[i]);
        }
        break;
    }
    i++;
  }

  if (state != 0) {
    printf("Error: Syntax error.\n");
  }
}