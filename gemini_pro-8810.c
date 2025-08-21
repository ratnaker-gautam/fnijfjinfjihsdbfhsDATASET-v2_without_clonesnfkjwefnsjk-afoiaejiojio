//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// A lively sorting algorithm that sorts an array of integers in ascending order.
void lively_sort(int *arr, int size) {
  // Initialize a lively music player.
  int music_player = 0;

  // Start sorting the array.
  for (int i = 0; i < size - 1; i++) {
    // Check if the current element is greater than the next element.
    if (arr[i] > arr[i + 1]) {
      // If it is, swap the two elements.
      int temp = arr[i];
      arr[i] = arr[i + 1];
      arr[i + 1] = temp;

      // Play a lively tune to celebrate the swap.
      switch (music_player) {
        case 0:
          printf("♪♫ Doo-doo-doo-doo-doo-doo ♫♪\n");
          break;
        case 1:
          printf("♪♫ La-la-la-la-la-la-la ♫♪\n");
          break;
        case 2:
          printf("♪♫ Ba-da-ba-da-ba-da-ba ♫♪\n");
          break;
        default:
          printf("♪♫ Random lively tune ♫♪\n");
          break;
      }

      // Increment the music player to play a different tune next time.
      music_player = (music_player + 1) % 3;
    }
  }
}

int main() {
  // Initialize an array of integers.
  int arr[] = {5, 3, 1, 2, 4};
  int size = sizeof(arr) / sizeof(arr[0]);

  // Sort the array using the lively sorting algorithm.
  lively_sort(arr, size);

  // Print the sorted array.
  printf("Sorted array: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}