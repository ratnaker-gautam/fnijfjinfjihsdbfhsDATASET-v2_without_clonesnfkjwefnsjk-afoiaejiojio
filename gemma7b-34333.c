//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];
  char *ptr = buffer;
  int state = 0;
  int brackets = 0;

  printf("Enter C syntax: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Lexical analysis
  while (*ptr) {
    switch (state) {
      case 0:
        if (*ptr == '{' || *ptr == '[') {
          brackets++;
          state = 1;
        } else if (*ptr == ')') {
          brackets--;
          state = 0;
        } else if (isalnum(*ptr)) {
          state = 2;
        } else if (*ptr == ';') {
          state = 0;
        }
        break;

      case 1:
        if (*ptr == '}') {
          brackets--;
          state = 0;
        } else if (*ptr == '[') {
          brackets++;
          state = 1;
        } else if (isalnum(*ptr)) {
          state = 2;
        } else if (*ptr == ';') {
          state = 0;
        }
        break;

      case 2:
        if (isalnum(*ptr)) {
          state = 2;
        } else if (*ptr == ';') {
          state = 0;
        }
        break;
    }
    ptr++;
  }

  // Print the number of brackets
  printf("Number of brackets: %d\n", brackets);

  return 0;
}