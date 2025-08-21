//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];

  // Read the source code from the user
  printf("Enter the source code: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Remove all comments from the source code
  char *p = buffer;
  char *q = buffer;
  while (*p) {
    if (*p == '/' && *(p + 1) == '/') {
      p++;
      while (*p && *p != '\n') {
        *q = *p;
        p++;
        q++;
      }
    } else {
      *q = *p;
      q++;
    }
    p++;
  }

  // Format the remaining code
  q = buffer;
  while (*q) {
    *q = toupper(*q);
    if (*q == '{') {
      printf("  ");
    } else if (*q == ')') {
      printf(")\n");
    } else {
      printf("%c ", *q);
    }
    q++;
  }

  // Print the beautified code
  printf("\nThe beautified code is:\n\n");
  printf("%s", buffer);

  return 0;
}