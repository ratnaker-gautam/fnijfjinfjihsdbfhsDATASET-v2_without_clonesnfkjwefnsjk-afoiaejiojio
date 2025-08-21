//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_SNAKES 5

void snake_char(char *name, int len) {
  int i;
  for (i = 0; i < len; i++) {
    if (i % 2 == 0) {
      name[i] = 'A';
    } else {
      name[i] = 'a';
    }
  }
}

void snake_generator(char *name, int len) {
  int i;
  for (i = 0; i < len; i++) {
    if (i % 2 == 0) {
      name[i] = 'B';
    } else {
      name[i] = 'b';
    }
  }
}

void snake_mutator(char *name, int len) {
  int i;
  for (i = 0; i < len; i++) {
    if (i % 2 == 0) {
      name[i] = 'C';
    } else {
      name[i] = 'c';
    }
  }
}

int main() {
  int i, j, k;
  char name[MAX_NAME_LEN];
  char snakes[MAX_SNAKES][MAX_NAME_LEN];

  // Initialize the snakes
  for (i = 0; i < MAX_SNAKES; i++) {
    snakes[i][0] = 'A';
    snakes[i][1] = 'a';
  }

  // Generate the names
  for (i = 0; i < MAX_SNAKES; i++) {
    snake_generator(snakes[i], MAX_NAME_LEN);
  }

  // Mutate the names
  for (i = 0; i < MAX_SNAKES; i++) {
    snake_mutator(snakes[i], MAX_NAME_LEN);
  }

  // Print the snakes
  for (i = 0; i < MAX_SNAKES; i++) {
    printf("%s\n", snakes[i]);
  }

  return 0;
}