//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

// Define custom error codes
#define ERROR_OUT_OF_RANGE -1
#define ERROR_INVALID_ARGUMENT -2
#define ERROR_MEMORY_ALLOCATION -3

// Custom error handling function
void handleError(int errorCode) {
  switch (errorCode) {
    case ERROR_OUT_OF_RANGE:
      printf("Error: Value out of range.\n");
      break;
    case ERROR_INVALID_ARGUMENT:
      printf("Error: Invalid argument.\n");
      break;
    case ERROR_MEMORY_ALLOCATION:
      printf("Error: Memory allocation failed.\n");
      break;
    default:
      printf("Error: Unknown error occurred.\n");
  }

  // Exit the program with an error code
  exit(errorCode);
}

// Function to validate input
int validateInput(int input) {
  if (input < 0) {
    handleError(ERROR_OUT_OF_RANGE);
  }
  return input;
}

// Function to allocate memory
void* allocateMemory(size_t size) {
  void* ptr = malloc(size);
  if (ptr == NULL) {
    handleError(ERROR_MEMORY_ALLOCATION);
  }
  return ptr;
}

// Main function
int main() {
  // Validate user input
  int input = validateInput(-5);

  // Allocate memory
  int* ptr = (int*)allocateMemory(sizeof(int));

  // Use the allocated memory
  *ptr = input;

  // Free the allocated memory
  free(ptr);

  return 0;
}