//Gemma-7B DATASET v1.0 Category: Greedy Algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

int main()
{
  // Define an array of integers.
  int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

  // Sort the array in descending order.
  quickSort(arr, 0, 9);

  // Print the sorted array.
  for (int i = 0; i < 10; i++)
  {
    printf("%d ", arr[i]);
  }

  printf("\n");

  return 0;
}

void quickSort(int arr[], int low, int high)
{
  if (low < high)
  {
    int partitionIndex = partition(arr, low, high);

    quickSort(arr, low, partitionIndex - 1);
    quickSort(arr, partitionIndex + 1, high);
  }
}

int partition(int arr[], int low, int high)
{
  int pivot = arr[high];
  int i = (low - 1);

  for (int j = low; j < high; j++)
  {
    if (arr[j] <= pivot)
    {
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