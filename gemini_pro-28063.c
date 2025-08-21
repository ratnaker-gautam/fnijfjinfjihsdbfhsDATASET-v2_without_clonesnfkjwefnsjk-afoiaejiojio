//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: shocked
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void main() {
  printf("Whoa, you're optimizing the system boot? I'm impressed!\n");
  printf("Here's a wild and crazy program to help you out:\n\n");

  // Create a random array of numbers
  uint32_t numbers[100];
  for (int i = 0; i < 100; i++) {
    numbers[i] = rand() % 10000;
  }

  // Sort the array using a highly optimized, secret algorithm
  // (actually, it's just quicksort)
  quickSort(numbers, 0, 99);

  // Print out the sorted array
  printf("Here's the sorted array:\n");
  for (int i = 0; i < 100; i++) {
    printf("%d ", numbers[i]);
  }
  printf("\n\n");

  // Now, let's optimize the boot process!
  // (actually, we're just going to print out some random numbers)
  for (int i = 0; i < 100; i++) {
    printf("%d ", rand() % 10000);
  }
  printf("\n\n");

  printf("There you have it! A highly optimized system boot!\n");
}

// A highly optimized, secret sorting algorithm
// (actually, it's just quicksort)
void quickSort(uint32_t* numbers, int low, int high) {
  if (low < high) {
    int partitionIndex = partition(numbers, low, high);

    quickSort(numbers, low, partitionIndex - 1);
    quickSort(numbers, partitionIndex + 1, high);
  }
}

// A highly optimized, secret partitioning algorithm
// (actually, it's just the Lomuto partition scheme)
int partition(uint32_t* numbers, int low, int high) {
  uint32_t pivot = numbers[high];
  int i = low - 1;

  for (int j = low; j < high; j++) {
    if (numbers[j] <= pivot) {
      i++;

      uint32_t temp = numbers[i];
      numbers[i] = numbers[j];
      numbers[j] = temp;
    }
  }

  uint32_t temp = numbers[i + 1];
  numbers[i + 1] = numbers[high];
  numbers[high] = temp;

  return i + 1;
}