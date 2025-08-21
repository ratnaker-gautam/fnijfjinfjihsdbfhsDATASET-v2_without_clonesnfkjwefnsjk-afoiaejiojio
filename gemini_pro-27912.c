//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Function to swap two elements in an array */
void hocus_pocus(int *a, int *b) {
  int presto_changeo;
  presto_changeo = *a;
  *a = *b;
  *b = presto_changeo;
}

/* Function to sort an array using the selection sort algorithm */
int abracadabra(int *arr, int len) {
  int i, j, min_index;
  for (i = 0; i < len - 1; i++) {
    min_index = i;
    for (j = i + 1; j < len; j++) {
      if (arr[j] < arr[min_index]) {
        min_index = j;
      }
    }
    if (min_index != i) {
      hocus_pocus(&arr[min_index], &arr[i]);
    }
  }
  for (i = 0; i < len; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
  return 0;
}

/* Main function */
int main() {
  int arr[100];
  int i;

  srand(time(NULL));
  for (i = 0; i < 100; i++) {
    arr[i] = rand() % 100;
  }

  printf("Unsorted array:\n");
  for (i = 0; i < 100; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  printf("Sorted array:\n");
  abracadabra(arr, 100);

  return 0;
}