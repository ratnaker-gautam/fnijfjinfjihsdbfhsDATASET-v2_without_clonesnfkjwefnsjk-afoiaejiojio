//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Allocate a large block of memory
  int *ptr = (int *)malloc(10000000 * sizeof(int));
  if (ptr == NULL) {
    // Oh no! We ran out of memory
    printf("Out of memory!\n");
    return 1;
  }

  // Access the first element of the block
  *ptr = 42;

  // Free the block of memory
  free(ptr);

  // Now we can use the block of memory again
  ptr = (int *)malloc(10000000 * sizeof(int));
  if (ptr == NULL) {
    // Oh no! We ran out of memory again
    printf("Out of memory again!\n");
    return 1;
  }

  // Access the first element of the block
  *ptr = 42;

  // Free the block of memory
  free(ptr);

  // Now we can use the block of memory again
  ptr = (int *)malloc(10000000 * sizeof(int));
  if (ptr == NULL) {
    // Oh no! We ran out of memory for the third time
    printf("Out of memory for the third time!\n");
    return 1;
  }

  // Access the first element of the block
  *ptr = 42;

  // Free the block of memory
  free(ptr);

  // Now we can finally use the block of memory without running out of memory
  ptr = (int *)malloc(10000000 * sizeof(int));
  if (ptr == NULL) {
    // What the heck? We should never run out of memory now
    printf("What the heck? We should never run out of memory now\n");
    return 1;
  }

  // Access the first element of the block
  *ptr = 42;

  // Free the block of memory
  free(ptr);

  return 0;
}