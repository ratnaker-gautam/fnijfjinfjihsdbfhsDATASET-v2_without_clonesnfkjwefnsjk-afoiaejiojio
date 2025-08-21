//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 1000000

int main(void) {
  // Generate a random array of integers
  int array[MAX_SIZE];
  srand(time(NULL));
  for (int i = 0; i < MAX_SIZE; i++) {
    array[i] = rand() % MAX_SIZE;
  }

  // Sort the array using the quicksort algorithm
  int left = 0;
  int right = MAX_SIZE - 1;
  quicksort(array, left, right);

  // Print the sorted array to a file
  FILE *fp = fopen("sorted_array.txt", "w");
  for (int i = 0; i < MAX_SIZE; i++) {
    fprintf(fp, "%d\n", array[i]);
  }
  fclose(fp);

  return 0;
}

void quicksort(int *array, int left, int right) {
  if (left >= right) {
    return;
  }

  int pivot = array[(left + right) / 2];

  int i = left;
  int j = right;

  while (i <= j) {
    while (array[i] < pivot) {
      i++;
    }

    while (array[j] > pivot) {
      j--;
    }

    if (i <= j) {
      int temp = array[i];
      array[i] = array[j];
      array[j] = temp;
      i++;
      j--;
    }
  }

  quicksort(array, left, j);
  quicksort(array, i, right);
}