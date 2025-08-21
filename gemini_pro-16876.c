//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000000

int main() {
  // Initialize the array with random numbers
  int *array = (int *)malloc(SIZE * sizeof(int));
  for (int i = 0; i < SIZE; i++) {
    array[i] = rand();
  }

  // Benchmark the sorting algorithms
  clock_t start, end;

  // Bubble Sort
  start = clock();
  for (int i = 0; i < SIZE - 1; i++) {
    for (int j = 0; j < SIZE - i - 1; j++) {
      if (array[j] > array[j + 1]) {
        int temp = array[j];
        array[j] = array[j + 1];
        array[j + 1] = temp;
      }
    }
  }
  end = clock();
  printf("Bubble Sort time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

  // Selection Sort
  start = clock();
  for (int i = 0; i < SIZE - 1; i++) {
    int min_idx = i;
    for (int j = i + 1; j < SIZE; j++) {
      if (array[j] < array[min_idx]) {
        min_idx = j;
      }
    }
    int temp = array[i];
    array[i] = array[min_idx];
    array[min_idx] = temp;
  }
  end = clock();
  printf("Selection Sort time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

  // Insertion Sort
  start = clock();
  for (int i = 1; i < SIZE; i++) {
    int key = array[i];
    int j = i - 1;
    while (j >= 0 && array[j] > key) {
      array[j + 1] = array[j];
      j--;
    }
    array[j + 1] = key;
  }
  end = clock();
  printf("Insertion Sort time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

  // Quick Sort
  start = clock();
  quickSort(array, 0, SIZE - 1);
  end = clock();
  printf("Quick Sort time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

  // Merge Sort
  start = clock();
  mergeSort(array, 0, SIZE - 1);
  end = clock();
  printf("Merge Sort time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

  // Heap Sort
  start = clock();
  heapSort(array, SIZE);
  end = clock();
  printf("Heap Sort time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

  // Radix Sort
  start = clock();
  radixSort(array, SIZE);
  end = clock();
  printf("Radix Sort time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

  // Free the allocated memory
  free(array);

  return 0;
}

// Quick Sort
void quickSort(int *array, int low, int high) {
  if (low < high) {
    int pivot = array[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
      if (array[j] < pivot) {
        i++;
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
      }
    }

    int temp = array[i + 1];
    array[i + 1] = array[high];
    array[high] = temp;

    quickSort(array, low, i);
    quickSort(array, i + 2, high);
  }
}

// Merge Sort
void mergeSort(int *array, int low, int high) {
  if (low < high) {
    int mid = (low + high) / 2;
    mergeSort(array, low, mid);
    mergeSort(array, mid + 1, high);

    int *temp = (int *)malloc((high - low + 1) * sizeof(int));
    int i = low, j = mid + 1, k = 0;

    while (i <= mid && j <= high) {
      if (array[i] < array[j]) {
        temp[k++] = array[i++];
      } else {
        temp[k++] = array[j++];
      }
    }

    while (i <= mid) {
      temp[k++] = array[i++];
    }

    while (j <= high) {
      temp[k++] = array[j++];
    }

    for (int i = low; i <= high; i++) {
      array[i] = temp[i - low];
    }

    free(temp);
  }
}

// Heap Sort
void heapSort(int *array, int size) {
  for (int i = size / 2 - 1; i >= 0; i--) {
    heapify(array, size, i);
  }

  for (int i = size - 1; i >= 0; i--) {
    int temp = array[0];
    array[0] = array[i];
    array[i] = temp;

    heapify(array, i, 0);
  }
}

void heapify(int *array, int size, int root) {
  int largest = root;
  int left = 2 * root + 1;
  int right = 2 * root + 2;

  if (left < size && array[left] > array[largest]) {
    largest = left;
  }

  if (right < size && array[right] > array[largest]) {
    largest = right;
  }

  if (largest != root) {
    int temp = array[root];
    array[root] = array[largest];
    array[largest] = temp;

    heapify(array, size, largest);
  }
}

// Radix Sort
void radixSort(int *array, int size) {
  int max = array[0];
  for (int i = 1; i < size; i++) {
    if (array[i] > max) {
      max = array[i];
    }
  }

  for (int exp = 1; max / exp > 0; exp *= 10) {
    int *count = (int *)calloc(10, sizeof(int));
    int *output = (int *)malloc(size * sizeof(int));

    for (int i = 0; i < size; i++) {
      count[(array[i] / exp) % 10]++;
    }

    for (int i = 1; i < 10; i++) {
      count[i] += count[i - 1];
    }

    int i = size - 1;
    while (i >= 0) {
      output[count[(array[i] / exp) % 10] - 1] = array[i];
      count[(array[i] / exp) % 10]--;
      i--;
    }

    for (int i = 0; i < size; i++) {
      array[i] = output[i];
    }

    free(count);
    free(output);
  }
}