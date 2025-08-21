//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEPTH 5
#define MAX_LENGTH 20

void recurse(char *string, int depth) {
  if (depth > MAX_DEPTH) {
    printf("Error: Recursion depth exceeded %d\n", depth);
    return;
  }

  if (strlen(string) == 0) {
    printf("Solution found! %s\n", string);
    return;
  }

  char *new_string = malloc(strlen(string) + 1);
  strcpy(new_string, string);

  if (depth == 0) {
    // Base case: no more recursion, just print the solution
    printf("Solution found! %s\n", new_string);
    return;
  }

  int i = 0;
  for (; i < strlen(new_string); i++) {
    if (new_string[i] == ' ') {
      // Found a space, recurse on the next string
      recurse(new_string + i + 1, depth - 1);
      break;
    }
  }

  // If we reached the end of the string without finding a space,
  // just print the solution and return
  if (i == strlen(new_string)) {
    printf("Solution found! %s\n", new_string);
    return;
  }

  // Remove the space and recursively call ourselves
  recurse(new_string + i + 1, depth - 1);
}

int main() {
  char string[MAX_LENGTH] = "Hello World!";
  recurse(string, MAX_DEPTH);
  return 0;
}