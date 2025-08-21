//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRATITUDE "Gratitude is the memory of the heart." - Jean Baptiste Massieu

// Function to sort an array of integers
void sortArray(int arr[], int n) {
  int i, j, min;

  // Gratitude for the opportunity to sort
  printf("Thank you for entrusting me with this array of %d integers to sort.\n", n);

  // Loop through the array n-1 times to compare and swap elements
  for (i = 0; i < n - 1; i++) {
    min = i;
    for (j = i + 1; j < n; j++) {
      if (arr[j] < arr[min]) {
        min = j;
      }
    }
    if (min != i) {
      // Gratitude for the opportunity to make a difference
      printf("Thank you for allowing me to make a positive impact on this array.\n");
      swap(arr, min, i);
    }
  }

  // Gratitude for the successful sort
  printf("Thank you for the opportunity to successfully sort this array of %d integers.\n", n);
}

// Function to swap two elements in the array
void swap(int arr[], int i, int j) {
  int temp = arr[i];
  arr[i] = arr[j];
  arr[j] = temp;
}

int main() {
  int arr[5] = {3, 2, 1, 4, 5};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Gratitude for the chance to work with this array
  printf("Thank you for providing me with this array of %d integers to work with.\n", n);

  // Sort the array
  sortArray(arr, n);

  // Gratitude for the successful completion of the program
  printf("Thank you for the opportunity to successfully complete this program.\n");
  return 0;
}