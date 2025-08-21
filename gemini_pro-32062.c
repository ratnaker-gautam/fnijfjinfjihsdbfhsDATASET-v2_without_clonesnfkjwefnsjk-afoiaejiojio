//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print an array
void printArray(int *arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Function to generate a random array
void generateRandomArray(int *arr, int n) {
  for (int i = 0; i < n; i++) {
    arr[i] = rand() % 100;
  }
}

// Function to sort an array using bubble sort
void bubbleSort(int *arr, int n) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        int temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }
}

// Function to partition an array using the Lomuto partition scheme
int partition(int *arr, int low, int high) {
  int pivot = arr[high];
  int i = (low - 1);

  for (int j = low; j <= high - 1; j++) {
    if (arr[j] < pivot) {
      i++;
      int temp = arr[i];
      arr[i] = arr[j];
      arr[j] = temp;
    }
  }
  int temp = arr[i + 1];
  arr[i + 1] = arr[high];
  arr[high] = temp;
  return (i + 1);
}

// Function to sort an array using the Quick Sort algorithm
void quickSort(int *arr, int low, int high) {
  if (low < high) {
    int pi = partition(arr, low, high);
    quickSort(arr, low, pi - 1);
    quickSort(arr, pi + 1, high);
  }
}

// Function to merge two sorted arrays
void merge(int *arr, int left, int mid, int right) {
  int i, j, k;
  int n1 = mid - left + 1;
  int n2 = right - mid;

  int L[n1], R[n2];

  for (i = 0; i < n1; i++) L[i] = arr[left + i];
  for (j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

  i = 0;
  j = 0;
  k = left;

  while (i < n1 && j < n2) {
    if (L[i] <= R[j]) { arr[k] = L[i]; i++; } else { arr[k] = R[j]; j++; }
    k++;
  }

  while (i < n1) { arr[k] = L[i]; i++; k++; }
  while (j < n2) { arr[k] = R[j]; j++; k++; }
}

// Function to sort an array using the Merge Sort algorithm
void mergeSort(int *arr, int left, int right) {
  if (left < right) {
    int mid = (left + right) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
  }
}

// Function to sort an array using the Heap Sort algorithm
void heapify(int *arr, int n, int i) {
  int largest = i;
  int left = 2 * i + 1;
  int right = 2 * i + 2;

  if (left < n && arr[left] > arr[largest]) largest = left;
  if (right < n && arr[right] > arr[largest]) largest = right;

  if (largest != i) {
    int temp = arr[i];
    arr[i] = arr[largest];
    arr[largest] = temp;
    heapify(arr, n, largest);
  }
}

// Function to sort an array using the Heap Sort algorithm
void heapSort(int *arr, int n) {
  for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i);

  for (int i = n - 1; i >= 0; i--) {
    int temp = arr[0];
    arr[0] = arr[i];
    arr[i] = temp;
    heapify(arr, i, 0);
  }
}

// Function to sort an array using the Counting Sort algorithm
void countingSort(int *arr, int n, int exp) {
  int output[n];
  int count[10] = {0};
  int i;

  for (i = 0; i < n; i++) count[(arr[i] / exp) % 10]++;
  for (i = 1; i < 10; i++) count[i] += count[i - 1];

  i = n - 1;
  while (i >= 0) {
    output[count[(arr[i] / exp) % 10] - 1] = arr[i];
    count[(arr[i] / exp) % 10]--;
    i--;
  }
  for (i = 0; i < n; i++) arr[i] = output[i];
}

// Function to sort an array using the Radix Sort algorithm
void radixSort(int *arr, int n) {
  int max = arr[0];
  int exp;
  int i;

  for (i = 1; i < n; i++) {
    if (arr[i] > max) max = arr[i];
  }
  exp = 1;
  while (max / exp > 0) {
    countingSort(arr, n, exp);
    exp *= 10;
  }
}

// Driver code to test the sorting functions
int main() {
  int arr[] = {8, 5, 2, 9, 1, 7, 3, 6, 4};
  int n = sizeof(arr) / sizeof(arr[0]);

  printf("Original array:\n");
  printArray(arr, n);

  printf("Bubble Sort:\n");
  bubbleSort(arr, n);
  printArray(arr, n);

  printf("Quick Sort:\n");
  quickSort(arr, 0, n - 1);
  printArray(arr, n);

  printf("Merge Sort:\n");
  mergeSort(arr, 0, n - 1);
  printArray(arr, n);

  printf("Heap Sort:\n");
  heapSort(arr, n);
  printArray(arr, n);

  printf("Counting Sort:\n");
  countingSort(arr, n, 1);
  printArray(arr, n);

  printf("Radix Sort:\n");
  radixSort(arr, n);
  printArray(arr, n);

  return 0;
}