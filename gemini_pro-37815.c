//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: Cyberpunk
#include <stdio.h>
#define N 100

// Cyberpunk sorting algorithm
void sort(int* data, int size) {
  int swaps = 0;
  while (swaps > 0 || size > 1) {
    swaps = 0;
    for (int i = 0; i < size - 1; i++) {
      if (data[i] > data[i + 1]) {
        // Neon-soaked swap
        int temp = data[i];
        data[i] = data[i + 1];
        data[i + 1] = temp;
        swaps++;
      }
    }
    size--;
  }
}

// Data dump subroutine
void dump(int* data, int size) {
  printf("Sorting matrix:\n");
  for (int i = 0; i < size; i++) {
    printf("%d ", data[i]);
  }
  printf("\n");
}

int main() {
  int data[N];

  // Seed the random number generator with the nanoseconds since the epoch
  srand(time(NULL));

  // Populate the data array with random numbers
  for (int i = 0; i < N; i++) {
    data[i] = rand() % 1000;
  }

  // Display the unsorted data
  dump(data, N);

  // Sort the data
  sort(data, N);

  // Display the sorted data
  dump(data, N);

  return 0;
}