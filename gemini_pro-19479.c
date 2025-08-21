//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// A custom sorting function that sorts an array of integers in ascending order using the bubble sort algorithm
void bubbleSort(int *arr, int n) {
  int i, j;
  for (i = 0; i < n - 1; i++) {
    for (j = 0; j < n - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        int temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }
}

// A custom sorting function that sorts an array of strings in ascending order using the selection sort algorithm
void selectionSort(char **arr, int n) {
  int i, j, min_idx;

  // One by one move boundary of unsorted subarray
  for (i = 0; i < n - 1; i++) {
    // Find the minimum element in unsorted subarray
    min_idx = i;
    for (j = i + 1; j < n; j++) {
      if (strcmp(arr[j], arr[min_idx]) < 0) {
        min_idx = j;
      }
    }

    // Swap the found minimum element with the first element
    char *temp = arr[min_idx];
    arr[min_idx] = arr[i];
    arr[i] = temp;
  }
}

// A custom sorting function that sorts an array of structures in ascending order using the insertion sort algorithm
typedef struct {
  int age;
  char *name;
} Person;

int comparePersons(const void *a, const void *b) {
  Person *p1 = (Person *)a;
  Person *p2 = (Person *)b;
  return p1->age - p2->age;
}

void insertionSort(Person *arr, int n) {
  int i, j;
  for (i = 1; i < n; i++) {
    Person key = arr[i];
    j = i - 1;

    // Move elements of arr[0...i-1], that are greater than key, to one position ahead of their current position
    while (j >= 0 && comparePersons(&arr[j], &key) > 0) {
      arr[j + 1] = arr[j];
      j = j - 1;
    }
    arr[j + 1] = key;
  }
}

// A custom sorting function that sorts an array of floating-point numbers in ascending order using the merge sort algorithm
void merge(float *arr, int left, int mid, int right) {
  int i, j, k;
  int n1 = mid - left + 1;
  int n2 = right - mid;

  // Create temp arrays
  float L[n1], R[n2];

  // Copy data to temp arrays L[] and R[]
  for (i = 0; i < n1; i++) {
    L[i] = arr[left + i];
  }
  for (j = 0; j < n2; j++) {
    R[j] = arr[mid + 1 + j];
  }

  // Merge the temp arrays back into arr[left...right]
  i = 0; // Initial index of first subarray
  j = 0; // Initial index of second subarray
  k = left; // Initial index of merged subarray
  while (i < n1 && j < n2) {
    if (L[i] <= R[j]) {
      arr[k] = L[i];
      i++;
    } else {
      arr[k] = R[j];
      j++;
    }
    k++;
  }

  // Copy the remaining elements of L[], if there are any
  while (i < n1) {
    arr[k] = L[i];
    i++;
    k++;
  }

  // Copy the remaining elements of R[], if there are any
  while (j < n2) {
    arr[k] = R[j];
    j++;
    k++;
  }
}

void mergeSort(float *arr, int left, int right) {
  if (left < right) {
    int mid = (left + right) / 2;

    // Sort first and second halves
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);

    // Merge the sorted halves
    merge(arr, left, mid, right);
  }
}

int main() {
  // An array of integers
  int arr1[] = {10, 7, 8, 9, 1, 5};
  int n1 = sizeof(arr1) / sizeof(arr1[0]);

  // Sort the array using bubble sort
  bubbleSort(arr1, n1);

  // Print the sorted array
  printf("Sorted array of integers: ");
  for (int i = 0; i < n1; i++) {
    printf("%d ", arr1[i]);
  }
  printf("\n");

  // An array of strings
  char *arr2[] = {"John", "Alice", "Bob", "Carol", "Dave", "Eve"};
  int n2 = sizeof(arr2) / sizeof(arr2[0]);

  // Sort the array using selection sort
  selectionSort(arr2, n2);

  // Print the sorted array
  printf("Sorted array of strings: ");
  for (int i = 0; i < n2; i++) {
    printf("%s ", arr2[i]);
  }
  printf("\n");

  // An array of structures
  Person arr3[] = {{20, "John"}, {30, "Alice"}, {15, "Bob"}, {25, "Carol"}, {18, "Dave"}, {22, "Eve"}};
  int n3 = sizeof(arr3) / sizeof(arr3[0]);

  // Sort the array using insertion sort
  insertionSort(arr3, n3);

  // Print the sorted array
  printf("Sorted array of structures: ");
  for (int i = 0; i < n3; i++) {
    printf("(%s, %d) ", arr3[i].name, arr3[i].age);
  }
  printf("\n");

  // An array of floating-point numbers
  float arr4[] = {1.2, 3.4, 5.6, 7.8, 9.0, 2.3, 4.5, 6.7, 8.9};
  int n4 = sizeof(arr4) / sizeof(arr4[0]);

  // Sort the array using merge sort
  mergeSort(arr4, 0, n4 - 1);

  // Print the sorted array
  printf("Sorted array of floating-point numbers: ");
  for (int i = 0; i < n4; i++) {
    printf("%.1f ", arr4[i]);
  }
  printf("\n");

  return 0;
}