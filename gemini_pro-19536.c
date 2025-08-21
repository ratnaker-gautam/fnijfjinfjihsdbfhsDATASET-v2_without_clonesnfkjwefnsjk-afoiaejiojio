//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX_SIZE 1000
#define MIN_VALUE 0
#define MAX_VALUE 1000

void bucketSort(int *array, int size)
{
  int i, j;
  int max = MAX_VALUE;
  int min = MIN_VALUE;
  int range = max - min;
  int numBuckets = (int)ceil((double)size / MAX_SIZE);
  int bucketSize = (int)ceil((double)range / numBuckets);

  // Create buckets
  int **buckets = (int **)malloc(sizeof(int *) * numBuckets);
  for (i = 0; i < numBuckets; i++)
  {
    buckets[i] = (int *)malloc(sizeof(int) * MAX_SIZE);
  }

  // Initialize buckets
  for (i = 0; i < numBuckets; i++)
  {
    for (j = 0; j < MAX_SIZE; j++)
    {
      buckets[i][j] = -1;
    }
  }

  // Distribute elements into buckets
  for (i = 0; i < size; i++)
  {
    int bucketIndex = (array[i] - min) / bucketSize;
    buckets[bucketIndex][i] = array[i];
  }

  // Sort elements in each bucket
  for (i = 0; i < numBuckets; i++)
  {
    insertionSort(buckets[i], MAX_SIZE);
  }

  // Concatenate sorted buckets into the original array
  int index = 0;
  for (i = 0; i < numBuckets; i++)
  {
    for (j = 0; j < MAX_SIZE; j++)
    {
      if (buckets[i][j] != -1)
      {
        array[index++] = buckets[i][j];
      }
    }
  }

  // Free memory
  for (i = 0; i < numBuckets; i++)
  {
    free(buckets[i]);
  }
  free(buckets);
}

void insertionSort(int *array, int size)
{
  int i, j;
  int key;

  for (i = 1; i < size; i++)
  {
    key = array[i];
    j = i - 1;

    while (j >= 0 && array[j] > key)
    {
      array[j + 1] = array[j];
      j--;
    }

    array[j + 1] = key;
  }
}

int main()
{
  int array[] = {4, 2, 3, 1, 7, 5, 6, 9, 8};
  int size = sizeof(array) / sizeof(array[0]);

  printf("Unsorted array:\n");
  for (int i = 0; i < size; i++)
  {
    printf("%d ", array[i]);
  }

  bucketSort(array, size);

  printf("\nSorted array:\n");
  for (int i = 0; i < size; i++)
  {
    printf("%d ", array[i]);
  }

  return 0;
}