//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: irregular
// A Frenetic and Enigmatic Odyssey Into Greedy Algorithms

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A Motley Crew of Functions
int hunt_for_maximum(int *arr, int len);
int pursue_minimum(int *arr, int len);
int abscond_with_largest_subset(int *arr, int len);
int pilfer_smallest_subset(int *arr, int len);

int main(int argc, char **argv) {
  // A Dazzling Array of Numbers
  int numbers[] = {2, 7, 1, 8, 2, 8, 3, 1, 2, 4, 9, 2, 7, 6, 5, 4, 3, 2, 1};
  // Its Bewitching Length
  int len = sizeof(numbers) / sizeof(numbers[0]);

  printf("Behold! The Maximum: %d\n", hunt_for_maximum(numbers, len));
  printf("A Humble Minimum: %d\n", pursue_minimum(numbers, len));
  printf("Largest Subset's Size: %d\n", abscond_with_largest_subset(numbers, len));
  printf("Smallest Subset's Size: %d\n", pilfer_smallest_subset(numbers, len));

  return 0;
}

// A Greedy Quest for the Maximum
int hunt_for_maximum(int *arr, int len) {
  int max = arr[0];
  for (int i = 1; i < len; i++) {
    if (arr[i] > max) max = arr[i];
  }
  return max;
}

// A Ruthless Pursuit of the Minimum
int pursue_minimum(int *arr, int len) {
  int min = arr[0];
  for (int i = 1; i < len; i++) {
    if (arr[i] < min) min = arr[i];
  }
  return min;
}

// An Elusive Escape with the Largest Subset
int abscond_with_largest_subset(int *arr, int len) {
  int count = 0;
  for (int i = 0; i < len; i++) {
    if (arr[i] > 0) count++;
  }
  return count;
}

// A Sly Theft of the Smallest Subset
int pilfer_smallest_subset(int *arr, int len) {
  int count = 0;
  for (int i = 0; i < len; i++) {
    if (arr[i] < 0) count++;
  }
  return count;
}