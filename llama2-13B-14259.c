//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SORT_MAX 100

// Function to sort an array of integers
void sortInts(int arr[SORT_MAX]) {
  int i, j, temp;
  for (i = 0; i < SORT_MAX - 1; i++) {
    for (j = i + 1; j < SORT_MAX; j++) {
      if (arr[i] > arr[j]) {
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
      }
    }
  }
}

// Function to sort an array of strings
void sortStrs(char arr[SORT_MAX][20]) {
  int i, j, temp;
  for (i = 0; i < SORT_MAX - 1; i++) {
    for (j = i + 1; j < SORT_MAX; j++) {
      if (strcmp(arr[i], arr[j]) > 0) {
        strcpy(arr[i], arr[j]);
        strcpy(arr[j], arr[i]);
      }
    }
  }
}

int main() {
  int arr[SORT_MAX] = {4, 2, 7, 1, 3};
  char strArr[SORT_MAX][20] = {"apple", "banana", "cherry", "orange", "grape"};

  sortInts(arr);
  sortStrs(strArr);

  printf("Sorted integers: ");
  for (int i = 0; i < SORT_MAX; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  printf("Sorted strings: ");
  for (int i = 0; i < SORT_MAX; i++) {
    printf("%s ", strArr[i]);
  }
  printf("\n");

  return 0;
}