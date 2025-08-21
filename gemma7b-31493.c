//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: portable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 256

int main() {
  char buffer[MAX_BUFFER_SIZE];
  char *p, *q;

  printf("Enter C code: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  p = buffer;
  q = buffer;

  // Remove comments and line numbers
  while (*p) {
    if (*p == '/' && p[1] == '/') {
      p++;
    } else if (*p >= 'a' && *p <= 'z') {
      *q++ = *p;
    } else if (*p == '\n') {
      *q++ = '\n';
    } else {
      *q++ = *p;
    }
    p++;
  }

  // Indent blocks
  for (p = buffer; *p; p++) {
    if (*p == '{' || *p == '}') {
      int numSpaces = 0;
      for (q = p; isspace(*q); q++) {
        numSpaces++;
      }
      for (q = p; q < buffer + MAX_BUFFER_SIZE; q++) {
        if (*q != '\n') {
          *q += numSpaces;
        }
      }
    }
  }

  // Print the beautified code
  printf("Beautified C code:\n");
  printf("%s", buffer);

  return 0;
}