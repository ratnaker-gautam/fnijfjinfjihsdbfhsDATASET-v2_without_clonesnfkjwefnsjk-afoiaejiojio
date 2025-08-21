//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of buckets
#define MAX_BUCKETS 10

// Define the maximum number of elements in a bucket
#define MAX_ELEMENTS_PER_BUCKET 10

// Create a bucket
typedef struct bucket {
  int size;
  int elements[MAX_ELEMENTS_PER_BUCKET];
} bucket;

// Create an array of buckets
bucket buckets[MAX_BUCKETS];

// Initialize the buckets
void initialize_buckets() {
  for (int i = 0; i < MAX_BUCKETS; i++) {
    buckets[i].size = 0;
  }
}

// Insert an element into a bucket
void insert_element(int element, int bucket_index) {
  if (buckets[bucket_index].size < MAX_ELEMENTS_PER_BUCKET) {
    buckets[bucket_index].elements[buckets[bucket_index].size] = element;
    buckets[bucket_index].size++;
  } else {
    printf("Error: Bucket is full\n");
  }
}

// Sort the elements in a bucket
void sort_bucket(int bucket_index) {
  for (int i = 0; i < buckets[bucket_index].size - 1; i++) {
    for (int j = i + 1; j < buckets[bucket_index].size; j++) {
      if (buckets[bucket_index].elements[i] > buckets[bucket_index].elements[j]) {
        int temp = buckets[bucket_index].elements[i];
        buckets[bucket_index].elements[i] = buckets[bucket_index].elements[j];
        buckets[bucket_index].elements[j] = temp;
      }
    }
  }
}

// Sort the elements in the array using bucket sort
void bucket_sort(int arr[], int size) {
  // Initialize the buckets
  initialize_buckets();

  // Insert the elements into the buckets
  for (int i = 0; i < size; i++) {
    int bucket_index = arr[i] / MAX_BUCKETS;
    insert_element(arr[i], bucket_index);
  }

  // Sort the elements in each bucket
  for (int i = 0; i < MAX_BUCKETS; i++) {
    sort_bucket(i);
  }

  // Concatenate the sorted buckets into the array
  int index = 0;
  for (int i = 0; i < MAX_BUCKETS; i++) {
    for (int j = 0; j < buckets[i].size; j++) {
      arr[index] = buckets[i].elements[j];
      index++;
    }
  }
}

// Print the array
void print_array(int arr[], int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Main function
int main() {
  // Get the input array
  int arr[] = {10, 7, 8, 9, 1, 5};
  int size = sizeof(arr) / sizeof(arr[0]);

  // Sort the array using bucket sort
  bucket_sort(arr, size);

  // Print the sorted array
  print_array(arr, size);

  return 0;
}