//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Function to sort an array of strings
void sortStrings(char** array) {
  int i, j, min_index;

  // Step 1: Find the minimum index
  min_index = 0;
  for (i = 1; i < MAX_LENGTH; i++) {
    if (strlen(array[i]) < strlen(array[min_index])) {
      min_index = i;
    }
  }

  // Step 2: Swap the first element with the smallest one
  swap(array[0], array[min_index]);

  // Step 3: Repeat steps 1 and 2 until the end of the array
  for (i = 1; i < MAX_LENGTH - 1; i++) {
    min_index = i;
    for (j = i + 1; j < MAX_LENGTH; j++) {
      if (strlen(array[j]) < strlen(array[min_index])) {
        min_index = j;
      }
    }
    swap(array[i], array[min_index]);
  }
}

// Function to swap two strings
void swap(char* a, char* b) {
  char temp[2 * strlen(a)];
  strcpy(temp, a);
  strcpy(a, b);
  strcpy(b, temp);
}

int main() {
  char* array[MAX_LENGTH] = {
    "The quick brown fox",
    "The lazy dog",
    "The clever cat",
    "The happy elephant",
    "The tired giraffe",
    "The playful monkey",
    "The busy beaver",
    "The clever rabbit"
  };

  sortStrings(array);

  // Print the sorted array
  for (int i = 0; i < MAX_LENGTH; i++) {
    printf("%s\n", array[i]);
  }

  return 0;
}