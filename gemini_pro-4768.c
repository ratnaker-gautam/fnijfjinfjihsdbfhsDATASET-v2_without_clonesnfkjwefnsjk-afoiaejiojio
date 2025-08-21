//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

// Define the data structure for an element in the array
typedef struct {
  int value;
  char letter;
} Element;

// Define the comparison function for sorting the elements
int compareElements(const void *a, const void *b) {
  const Element *elementA = (const Element *)a;
  const Element *elementB = (const Element *)b;

  // Sort by value in ascending order
  if (elementA->value < elementB->value) {
    return -1;
  } else if (elementA->value > elementB->value) {
    return 1;
  }

  // If the values are equal, sort by letter in ascending order
  else {
    return elementA->letter - elementB->letter;
  }
}

// Define the function to print the array
void printArray(Element *array, int size) {
  for (int i = 0; i < size; i++) {
    printf("(%d, %c) ", array[i].value, array[i].letter);
  }
  printf("\n");
}

int main() {
  // Create an array of elements
  Element array[MAX_SIZE];

  // Initialize the array with random values and letters
  for (int i = 0; i < MAX_SIZE; i++) {
    array[i].value = rand() % 100;
    array[i].letter = (char)('a' + (rand() % 26));
  }

  // Print the unsorted array
  printf("Unsorted array:\n");
  printArray(array, MAX_SIZE);

  // Sort the array using the qsort function
  qsort(array, MAX_SIZE, sizeof(Element), compareElements);

  // Print the sorted array
  printf("Sorted array:\n");
  printArray(array, MAX_SIZE);

  return 0;
}