//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: excited
// Brace yourselves, for an electrifying C Searching adventure!

#include <stdio.h>
#include <stdlib.h>

// Assembling the dynamic array, ready to soar through the data!
int* createArray(int size) {
  int* array = (int*)malloc(sizeof(int) * size);
  if (array == NULL) {
    printf("Oops! Memory allocation failed. Try again!");
    exit(1);
  }
  return array;
}

// Shuffling the array like a deck of cards, adding an element of surprise!
void shuffleArray(int* array, int size) {
  for (int i = 0; i < size; i++) {
    int randomIndex = rand() % size;
    int temp = array[i];
    array[i] = array[randomIndex];
    array[randomIndex] = temp;
  }
}

// The Binary Search: our lightning-fast hero!
int binarySearch(int* array, int size, int target) {
  int low = 0, high = size - 1;
  while (low <= high) {
    int mid = (low + high) / 2;
    if (array[mid] == target) {
      return mid;
    } else if (array[mid] < target) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }
  return -1;
}

// The Linear Search: our trusty sidekick, always eager to help!
int linearSearch(int* array, int size, int target) {
  for (int i = 0; i < size; i++) {
    if (array[i] == target) {
      return i;
    }
  }
  return -1;
}

int main() {
  // Setting the stage with a dynamic array of random numbers
  int size = 100;
  int* array = createArray(size);
  for (int i = 0; i < size; i++) {
    array[i] = rand() % 100;
  }

  // Introducing our target, the elusive number we're after
  int target = 42;
  printf("Prepare to witness the power of search algorithms!\n\n");

  // Unleashing the Binary Search, like a bolt of lightning!
  int binaryResult = binarySearch(array, size, target);
  if (binaryResult != -1) {
    printf("Binary Search strikes again! Target %d found at index %d.\n", target, binaryResult);
  } else {
    printf("Binary Search missed the target. Better luck next time!\n");
  }

  // Summoning the Linear Search, our reliable workhorse
  int linearResult = linearSearch(array, size, target);
  if (linearResult != -1) {
    printf("Linear Search shines! Target %d found at index %d.\n", target, linearResult);
  } else {
    printf("Linear Search couldn't find the target. The hunt continues!\n");
  }

  // Adding a dash of randomness to the array for extra excitement!
  printf("\nNow, let's shake things up with a surprise shuffle!\n");
  shuffleArray(array, size);

  // Rereleasing the Binary Search to chase the target through the shuffled array
  binaryResult = binarySearch(array, size, target);
  if (binaryResult != -1) {
    printf("Binary Search triumphs over the shuffle! Target %d found at index %d.\n", target, binaryResult);
  } else {
    printf("Binary Search couldn't catch the target this time. The shuffle was too strong!\n");
  }

  // Unleashing the Linear Search once more to prove its resilience
  linearResult = linearSearch(array, size, target);
  if (linearResult != -1) {
    printf("Linear Search perseveres! Target %d found at index %d, even after the shuffle.\n", target, linearResult);
  } else {
    printf("Linear Search couldn't keep up with the shuffle. The target remains elusive!\n");
  }

  // Releasing the resources, like a superhero disarming after a thrilling battle
  free(array);
  printf("\nThe search algorithms have completed their mission. May their brilliance inspire future programmers!\n");
  return 0;
}