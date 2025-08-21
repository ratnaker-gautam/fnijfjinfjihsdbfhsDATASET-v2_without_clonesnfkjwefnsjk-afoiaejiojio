//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];

  printf("Enter a C code snippet: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Remove trailing newline character
  buffer[strcspn(buffer, "\n")] = '\0';

  // Beautify the code
  beautify(buffer);

  // Print the beautified code
  printf("Beautified C code:\n\n%s\n", buffer);

  return 0;
}

void beautify(char *code) {
  // Indent all lines that start with a brace
  int i = 0;
  for (i = 0; code[i] != '\0'; i++) {
    if (code[i] == '{' && code[i-1] != '}') {
      int j = i + 1;
      while (code[j] != '}' && code[j] != '\0') {
        code[j] = code[j] - 2;
        j++;
      }
    }
  }

  // Add extra whitespace between statements
  for (i = 0; code[i] != '\0'; i++) {
    if (code[i] == ';') {
      code[i] = '\n';
    }
  }

  // Remove unnecessary parentheses
  for (i = 0; code[i] != '\0'; i++) {
    if (code[i] == '(' && code[i-1] == ')') {
      code[i] = ' ';
    }
  }
}