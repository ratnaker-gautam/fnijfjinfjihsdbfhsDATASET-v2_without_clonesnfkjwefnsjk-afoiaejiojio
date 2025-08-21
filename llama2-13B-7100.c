//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100
#define SORT_ALGO_CHOICE 3 // 0 for bubble sort, 1 for selection sort, 2 for insertion sort

// Function to generate a random array of integers
void generate_random_array(int arr[MAX_ARRAY_SIZE]) {
  int i, j, random_num;

  for (i = 0; i < MAX_ARRAY_SIZE; i++) {
    random_num = (int)rand() % 100;
    arr[i] = random_num;
  }
}

// Function to print the array
void print_array(int arr[MAX_ARRAY_SIZE]) {
  int i;

  printf("Original array: ");
  for (i = 0; i < MAX_ARRAY_SIZE; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Function to sort the array using the chosen algorithm
void sort_array(int arr[MAX_ARRAY_SIZE], int algo_choice) {
  int i, j, temp;

  switch (algo_choice) {
    case 0: // Bubble sort
      for (i = 0; i < MAX_ARRAY_SIZE - 1; i++) {
        for (j = 0; j < MAX_ARRAY_SIZE - i - 1; j++) {
          if (arr[j] > arr[j + 1]) {
            temp = arr[j];
            arr[j] = arr[j + 1];
            arr[j + 1] = temp;
          }
        }
      }
      break;
    case 1: // Selection sort
      for (i = 0; i < MAX_ARRAY_SIZE - 1; i++) {
        int min_idx = i;
        for (j = i + 1; j < MAX_ARRAY_SIZE; j++) {
          if (arr[j] < arr[min_idx]) {
            min_idx = j;
          }
        }
        if (min_idx != i) {
          temp = arr[i];
          arr[i] = arr[min_idx];
          arr[min_idx] = temp;
        }
      }
      break;
    case 2: // Insertion sort
      for (i = 1; i < MAX_ARRAY_SIZE; i++) {
        int j = i - 1;
        while (j >= 0 && arr[j] > arr[i]) {
          arr[j + 1] = arr[j];
          j -= 1;
        }
        arr[j + 1] = arr[i];
      }
      break;
    default:
      printf("Invalid algorithm choice\n");
      return;
  }

  printf("Sorted array: ");
  for (i = 0; i < MAX_ARRAY_SIZE; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  int arr[MAX_ARRAY_SIZE];
  int algo_choice;

  // Generate a random array of integers
  generate_random_array(arr);

  // Print the original array
  print_array(arr);

  // Ask the user to choose the sorting algorithm
  printf("Choose a sorting algorithm (0 for bubble sort, 1 for selection sort, 2 for insertion sort): ");
  scanf("%d", &algo_choice);

  // Sort the array using the chosen algorithm
  sort_array(arr, algo_choice);

  return 0;
}