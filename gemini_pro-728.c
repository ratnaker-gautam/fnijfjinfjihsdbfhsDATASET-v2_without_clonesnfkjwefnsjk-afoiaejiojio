//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// This is the main function. It's the entry point of the program.
int main() {
  // Let's declare an array of integers. We'll use this array to demonstrate our searching algorithm.
  int array[ARRAY_SIZE];

  // Now, let's fill the array with random integers.
  srand(time(NULL));
  for (int i = 0; i < ARRAY_SIZE; i++) {
    array[i] = rand() % 100;
  }

  // Let's print the array to the console so we can see what we're working with.
  printf("Here's the array we're going to search:\n");
  for (int i = 0; i < ARRAY_SIZE; i++) {
    printf("%d ", array[i]);
  }
  printf("\n\n");

  // Now, let's ask the user to enter a number they want to search for in the array.
  int target;
  printf("Enter a number to search for: ");
  scanf("%d", &target);

  // Let's write a binary search function. Binary search is a very efficient searching algorithm that works on sorted arrays.
  // It repeatedly divides the search space in half until the target element is found or the search space is exhausted.
  int binary_search(int arr[], int size, int target) {
    int low = 0;
    int high = size - 1;

    while (low <= high) {
      int mid = (low + high) / 2;
      if (arr[mid] == target) {
        return mid;
      } else if (arr[mid] < target) {
        low = mid + 1;
      } else {
        high = mid - 1;
      }
    }

    return -1; // Target not found
  }

  // Let's call the binary search function to find the index of the target element in the array.
  int index = binary_search(array, ARRAY_SIZE, target);

  // Now, let's print the result to the console.
  if (index == -1) {
    printf("Sorry, the target element was not found in the array.\n");
  } else {
    printf("The target element was found at index %d in the array.\n", index);
  }

  return 0;
}