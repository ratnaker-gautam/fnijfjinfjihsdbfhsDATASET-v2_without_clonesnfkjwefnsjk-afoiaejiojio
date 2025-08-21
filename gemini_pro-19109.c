//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Variables and constants
  int i, j, k, l, m, n;
  const int MAX_VALUE = 100;
  int arr[MAX_VALUE];
  double avg, sum = 0;

  // Random number generation
  srand(time(NULL));
  for (i = 0; i < MAX_VALUE; i++) {
    arr[i] = rand() % MAX_VALUE;
  }

  // Calculate sum and average
  for (j = 0; j < MAX_VALUE; j++) {
    sum += arr[j];
  }
  avg = sum / MAX_VALUE;

  // Find maximum and minimum elements
  k = arr[0];
  l = arr[0];
  for (m = 1; m < MAX_VALUE; m++) {
    if (arr[m] > k) {
      k = arr[m];
    }
    if (arr[m] < l) {
      l = arr[m];
    }
  }

  // Find element with most occurrences
  n = arr[0];
  int max_count = 1;
  for (i = 1; i < MAX_VALUE; i++) {
    int count = 0;
    for (j = 0; j < MAX_VALUE; j++) {
      if (arr[i] == arr[j]) {
        count++;
      }
    }
    if (count > max_count) {
      max_count = count;
      n = arr[i];
    }
  }

  // Print statistics
  printf("Average: %f\n", avg);
  printf("Maximum: %d\n", k);
  printf("Minimum: %d\n", l);
  printf("Element with most occurrences: %d (%d times)\n", n, max_count);

  return 0;
}