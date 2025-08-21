//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// Shuffle an array.
void shuffle(int *a, int n) {
  for (int i = 0; i < n; i++) {
    int j = rand() % n;
    int tmp = a[i];
    a[i] = a[j];
    a[j] = tmp;
  }
}

// Sort an array using the Fisher-Yates-Knuth shuffle algorithm.
void sort(int *a, int n) {
  shuffle(a, n);
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      if (a[i] > a[j]) {
        int tmp = a[i];
        a[i] = a[j];
        a[j] = tmp;
      }
    }
  }
}

// Test the sorting algorithm.
int main(void) {
  // Create an array of random numbers.
  int a[100];
  for (int i = 0; i < 100; i++) {
    a[i] = rand() % 100;
  }

  // Sort the array.
  sort(a, 100);

  // Print the sorted array.
  for (int i = 0; i < 100; i++) {
    printf("%d ", a[i]);
  }
  printf("\n");

  // Assert that the array is sorted.
  for (int i = 0; i < 99; i++) {
    assert(a[i] <= a[i + 1]);
  }

  return 0;
}