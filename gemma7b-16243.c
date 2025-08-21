//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char str[1024];
  printf("Enter a C syntax expression: ");
  fgets(str, 1024, stdin);

  // Lexical analysis
  char *ptr = str;
  int state = 0; // 0: normal, 1: identifier, 2: number, 3: string
  while (*ptr) {
    switch (state) {
      case 0:
        if (isalnum(*ptr)) {
          state = 1;
        } else if (isdigit(*ptr)) {
          state = 2;
        } else if (*ptr == '"') {
          state = 3;
        } else {
          printf("Syntax error: unexpected character.\n");
          exit(1);
        }
        break;
      case 1:
        if (isalnum(*ptr)) {
          // Continue identifier
        } else {
          state = 0;
          printf("Identifier: %s\n", ptr - str);
        }
        break;
      case 2:
        if (isdigit(*ptr)) {
          // Continue number
        } else {
          state = 0;
          printf("Number: %d\n", atoi(ptr - str));
        }
        break;
      case 3:
        if (*ptr == '"') {
          state = 0;
          printf("String: %s\n", ptr - str);
        } else {
          printf("Syntax error: incomplete string.\n");
          exit(1);
        }
        break;
    }
    ptr++;
  }

  // Check if remaining characters are consumed
  if (state != 0) {
    printf("Syntax error: incomplete expression.\n");
    exit(1);
  }

  return 0;
}