//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void bubbleSort(int arr[ARRAY_SIZE]);
void insertionSort(int arr[ARRAY_SIZE]);
void selectionSort(int arr[ARRAY_SIZE]);

int main() {
  int arr[ARRAY_SIZE] = {0};
  srand(time(NULL));

  // FILL THE ARRAY WITH RANDOM NUMBERS
  for (int i = 0; i < ARRAY_SIZE; i++) {
    arr[i] = rand() % 100;
  }

  // SORT THE ARRAY USING EACH ALGORITHM
  bubbleSort(arr);
  insertionSort(arr);
  selectionSort(arr);

  // PRINT THE SORTED ARRAY
  for (int i = 0; i < ARRAY_SIZE; i++) {
    printf("%d ", arr[i]);
  }

  return 0;
}

void bubbleSort(int arr[ARRAY_SIZE]) {
  int i, j, temp;

  // SORT THE ARRAY USING BUBBLE SORT
  for (i = 0; i < ARRAY_SIZE - 1; i++) {
    for (j = 0; j < ARRAY_SIZE - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }
}

void insertionSort(int arr[ARRAY_SIZE]) {
  int i, j, temp;

  // SORT THE ARRAY USING INSERTION SORT
  for (i = 1; i < ARRAY_SIZE; i++) {
    temp = arr[i];
    j = i - 1;

    while (j >= 0 && arr[j] > temp) {
      arr[j + 1] = arr[j];
      j -= 1;
    }
    arr[j + 1] = temp;
  }
}

void selectionSort(int arr[ARRAY_SIZE]) {
  int i, j, min, temp;

  // SORT THE ARRAY USING SELECTION SORT
  for (i = 0; i < ARRAY_SIZE - 1; i++) {
    min = i;
    for (j = i + 1; j < ARRAY_SIZE; j++) {
      if (arr[j] < arr[min]) {
        min = j;
      }
    }
    if (min != i) {
      temp = arr[i];
      arr[i] = arr[min];
      arr[min] = temp;
    }
  }
}