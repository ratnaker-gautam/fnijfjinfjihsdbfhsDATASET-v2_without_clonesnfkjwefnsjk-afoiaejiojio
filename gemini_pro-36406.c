//GEMINI-pro DATASET v1.0 Category: Educational ; Style: satisfied
#include <stdio.h>
#define MAX_SIZE 100

// Function to find the largest element in an array
int findLargest(int arr[], int n) {
  int largest = arr[0];
  for (int i = 1; i < n; i++) {
    if (arr[i] > largest) {
      largest = arr[i];
    }
  }
  return largest;
}

// Function to find the smallest element in an array
int findSmallest(int arr[], int n) {
  int smallest = arr[0];
  for (int i = 1; i < n; i++) {
    if (arr[i] < smallest) {
      smallest = arr[i];
    }
  }
  return smallest;
}

// Function to calculate the sum of all elements in an array
int findSum(int arr[], int n) {
  int sum = 0;
  for (int i = 0; i < n; i++) {
    sum += arr[i];
  }
  return sum;
}

// Function to calculate the average of all elements in an array
float findAverage(int arr[], int n) {
  float sum = findSum(arr, n);
  float average = sum / n;
  return average;
}

// Function to print an array
void printArray(int arr[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Function to sort an array in ascending order using the bubble sort algorithm
void bubbleSort(int arr[], int n) {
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

// Function to sort an array in descending order using the selection sort algorithm
void selectionSort(int arr[], int n) {
  for (int i = 0; i < n - 1; i++) {
    int minIndex = i;
    for (int j = i + 1; j < n; j++) {
      if (arr[j] < arr[minIndex]) {
        minIndex = j;
      }
    }
    int temp = arr[minIndex];
    arr[minIndex] = arr[i];
    arr[i] = temp;
  }
}

int main() {
  // Declare an array of integers
  int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Find the largest element in the array
  int largest = findLargest(arr, n);

  // Find the smallest element in the array
  int smallest = findSmallest(arr, n);

  // Calculate the sum of all elements in the array
  int sum = findSum(arr, n);

  // Calculate the average of all elements in the array
  float average = findAverage(arr, n);

  // Print the original array
  printf("Original array: ");
  printArray(arr, n);

  // Sort the array in ascending order using the bubble sort algorithm
  bubbleSort(arr, n);

  // Print the sorted array in ascending order
  printf("Sorted array in ascending order (bubble sort): ");
  printArray(arr, n);

  // Sort the array in descending order using the selection sort algorithm
  selectionSort(arr, n);

  // Print the sorted array in descending order
  printf("Sorted array in descending order (selection sort): ");
  printArray(arr, n);

  // Print the largest element in the array
  printf("Largest element: %d\n", largest);

  // Print the smallest element in the array
  printf("Smallest element: %d\n", smallest);

  // Print the sum of all elements in the array
  printf("Sum of all elements: %d\n", sum);

  // Print the average of all elements in the array
  printf("Average of all elements: %.2f\n", average);

  return 0;
}