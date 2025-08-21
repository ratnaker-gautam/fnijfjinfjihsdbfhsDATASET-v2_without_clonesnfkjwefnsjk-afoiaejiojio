//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom hash function
int my_hash(char *str) {
  int hash = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    hash = (hash * 31) + str[i];
  }
  return hash;
}

// Custom binary search function
int my_binary_search(int *arr, int size, int key) {
  int low = 0;
  int high = size - 1;
  while (low <= high) {
    int mid = (low + high) / 2;
    if (arr[mid] == key) {
      return mid;
    } else if (arr[mid] < key) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }
  return -1;
}

// Custom insertion sort function
void my_insertion_sort(int *arr, int size) {
  for (int i = 1; i < size; i++) {
    int key = arr[i];
    int j = i - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      j--;
    }
    arr[j + 1] = key;
  }
}

// Custom merge sort function
void merge(int *arr, int size, int mid) {
  int left_size = mid + 1;
  int right_size = size - left_size;
  int *left = malloc(left_size * sizeof(int));
  int *right = malloc(right_size * sizeof(int));
  memcpy(left, arr, left_size * sizeof(int));
  memcpy(right, arr + left_size, right_size * sizeof(int));

  int i = 0, j = 0, k = 0;
  while (i < left_size && j < right_size) {
    if (left[i] <= right[j]) {
      arr[k] = left[i];
      i++;
    } else {
      arr[k] = right[j];
      j++;
    }
    k++;
  }

  while (i < left_size) {
    arr[k] = left[i];
    i++;
    k++;
  }

  while (j < right_size) {
    arr[k] = right[j];
    j++;
    k++;
  }

  free(left);
  free(right);
}

void my_merge_sort(int *arr, int size) {
  if (size > 1) {
    int mid = size / 2;
    my_merge_sort(arr, mid);
    my_merge_sort(arr + mid, size - mid);
    merge(arr, size, mid);
  }
}

// Custom quick sort function
void my_quick_sort(int *arr, int size) {
  if (size > 1) {
    int pivot = arr[size / 2];
    int i = 0, j = size - 1;

    while (i <= j) {
      while (arr[i] < pivot) {
        i++;
      }

      while (arr[j] > pivot) {
        j--;
      }

      if (i <= j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
        i++;
        j--;
      }
    }

    my_quick_sort(arr, j);
    my_quick_sort(arr + i, size - i);
  }
}

int main() {
  // Create an array of 100 random numbers
  int arr[100];
  for (int i = 0; i < 100; i++) {
    arr[i] = rand() % 1000;
  }

  // Print the original array
  printf("Original array:\n");
  for (int i = 0; i < 100; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // Sort the array using custom insertion sort
  my_insertion_sort(arr, 100);

  // Print the sorted array
  printf("Sorted array (insertion sort):\n");
  for (int i = 0; i < 100; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // Search for a key in the sorted array using custom binary search
  int key = 500;
  int index = my_binary_search(arr, 100, key);
  if (index != -1) {
    printf("Key %d found at index %d using binary search\n", key, index);
  } else {
    printf("Key %d not found using binary search\n", key);
  }

  // Sort the array using custom merge sort
  my_merge_sort(arr, 100);

  // Print the sorted array
  printf("Sorted array (merge sort):\n");
  for (int i = 0; i < 100; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // Search for a key in the sorted array using custom binary search
  key = 750;
  index = my_binary_search(arr, 100, key);
  if (index != -1) {
    printf("Key %d found at index %d using binary search\n", key, index);
  } else {
    printf("Key %d not found using binary search\n", key);
  }

  // Sort the array using custom quick sort
  my_quick_sort(arr, 100);

  // Print the sorted array
  printf("Sorted array (quick sort):\n");
  for (int i = 0; i < 100; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // Search for a key in the sorted array using custom binary search
  key = 250;
  index = my_binary_search(arr, 100, key);
  if (index != -1) {
    printf("Key %d found at index %d using binary search\n", key, index);
  } else {
    printf("Key %d not found using binary search\n", key);
  }

  return 0;
}