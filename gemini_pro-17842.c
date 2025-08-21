//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>

// Declare the bucket sort function
void bucketSort(int *arr, int n);

// Declare the main function
int main()
{
  // Initialize an array of size 10
  int arr[] = {5, 3, 1, 7, 4, 1, 2, 8, 6, 4};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Print the unsorted array
  printf("Unsorted array: ");
  for (int i = 0; i < n; i++)
    printf("%d ", arr[i]);

  // Perform bucket sort on the array
  bucketSort(arr, n);

  // Print the sorted array
  printf("\nSorted array: ");
  for (int i = 0; i < n; i++)
    printf("%d ", arr[i]);

  return 0;
}

// Define the bucket sort function
void bucketSort(int *arr, int n)
{
  // Create an array of buckets
  int buckets[n];

  // Initialize all buckets to 0
  for (int i = 0; i < n; i++)
    buckets[i] = 0;

  // Distribute the elements of the array into the buckets
  for (int i = 0; i < n; i++)
    buckets[arr[i]]++;

  // Sort the elements in each bucket
  for (int i = 0; i < n; i++)
  {
    while (buckets[i] > 0)
    {
      // Find the first non-zero bucket
      while (buckets[i] == 0)
        i++;

      // Place the element in the correct sorted position
      for (int j = 0; j < n; j++)
      {
        if (arr[j] == i)
        {
          // Swap the element with the first unsorted element in the bucket
          int temp = arr[j];
          arr[j] = arr[i];
          arr[i] = temp;
          buckets[i]--;
          break;
        }
      }
    }
  }
}