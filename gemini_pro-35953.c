//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Macros for futuristic formatting
#define ARR_SIZE      50      // Array size
#define BUCKETS       100     // Number of buckets
#define CYBER_GREEN   "\x1b[92m"
#define CYBER_RED     "\x1b[91m"
#define CYBER_YELLOW  "\x1b[93m"
#define RESET          "\x1b[0m"

// Function to generate a random array of integers
int* generate_array(int size) {
  int* arr = (int*)malloc(size * sizeof(int));
  for (int i = 0; i < size; i++) {
    arr[i] = rand() % 1000;
  }
  return arr;
}

// Function to print an array
void print_array(int* arr, int size) {
  printf(CYBER_GREEN "[ ");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf(CYBER_GREEN "]" RESET "\n");
}

// Function to implement Bucket Sort
void bucket_sort(int* arr, int size) {
  // Create an array of empty buckets
  int** buckets = (int**)malloc(BUCKETS * sizeof(int*));
  for (int i = 0; i < BUCKETS; i++) {
    buckets[i] = NULL;
  }

  // Distribute elements into buckets
  for (int i = 0; i < size; i++) {
    int bucket_index = arr[i] / BUCKETS;
    if (buckets[bucket_index] == NULL) {
      buckets[bucket_index] = (int*)malloc(size * sizeof(int));
      buckets[bucket_index][0] = arr[i];
    } else {
      int* bucket = buckets[bucket_index];
      int j = 0;
      while (bucket[j] != 0 && bucket[j] < arr[i]) {
        j++;
      }
      for (int k = bucket[j] == 0 ? j : j + 1; k >= 0; k--) {
        bucket[k + 1] = bucket[k];
      }
      bucket[j] = arr[i];
    }
  }

  // Sort elements within each bucket
  for (int i = 0; i < BUCKETS; i++) {
    if (buckets[i] != NULL) {
      int* bucket = buckets[i];
      int bucket_size = 0;
      while (bucket[bucket_size] != 0) {
        bucket_size++;
      }
      _sort(bucket, bucket_size);
    }
  }

  // Concatenate sorted buckets into the original array
  int index = 0;
  for (int i = 0; i < BUCKETS; i++) {
    if (buckets[i] != NULL) {
      int* bucket = buckets[i];
      int bucket_size = 0;
      while (bucket[bucket_size] != 0) {
        bucket_size++;
      }
      for (int j = 0; j < bucket_size; j++) {
        arr[index++] = bucket[j];
      }
      free(buckets[i]);
    }
  }
  free(buckets);
}

// A futuristic sorting algorithm
void _sort(int* arr, int size) {
  for (int i = 0; i < size - 1; i++) {
    for (int j = i + 1; j < size; j++) {
      if (arr[j] < arr[i]) {
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
      }
    }
  }
}

int main() {
  // Seed random number generator
  srand(time(NULL));

  // Generate random array
  int* arr = generate_array(ARR_SIZE);

  // Print original array
  printf(CYBER_YELLOW "Original Array: " RESET "\n");
  print_array(arr, ARR_SIZE);

  // Sort the array using Bucket Sort
  bucket_sort(arr, ARR_SIZE);

  // Print sorted array
  printf(CYBER_RED "Sorted Array: " RESET "\n");
  print_array(arr, ARR_SIZE);

  free(arr);

  return 0;
}