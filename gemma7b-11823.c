//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: light-weight
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE] = "";

  printf("Enter C syntax: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Parse the C syntax
  int state = 0;
  char currentToken[MAX_BUFFER_SIZE] = "";
  for (int i = 0; buffer[i] != '\0'; i++) {
    switch (state) {
      case 0:
        if (buffer[i] == '{' || buffer[i] == '}') {
          state = 1;
          currentToken[0] = buffer[i];
        } else if (buffer[i] == '}' || buffer[i] == ';') {
          state = 2;
          currentToken[0] = buffer[i];
        } else if (buffer[i] == ' ') {
          state = 0;
          printf("Token: %s\n", currentToken);
          currentToken[0] = '\0';
        } else {
          currentToken[i] = buffer[i];
        }
        break;
      case 1:
        if (buffer[i] == '}') {
          state = 0;
          printf("Token: %s\n", currentToken);
          currentToken[0] = '\0';
        } else {
          currentToken[i] = buffer[i];
        }
        break;
      case 2:
        if (buffer[i] == ';') {
          state = 0;
          printf("Token: %s\n", currentToken);
          currentToken[0] = '\0';
        } else {
          currentToken[i] = buffer[i];
        }
        break;
    }
  }

  return 0;
}