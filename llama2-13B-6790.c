//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Gratitude-themed sorting function
void sortArrayGratefully(int arr[], int len) {
  int i, j, min;

  // Express gratitude for the array
  printf("Oh my, what a lovely array! Let me sort it for you:\n");

  // Loop through the array and find the smallest element
  for (i = 0; i < len - 1; i++) {
    min = i;
    for (j = i + 1; j < len; j++) {
      if (arr[j] < arr[min]) {
        min = j;
      }
    }
    if (min != i) {
      // Exchange the smallest element with the current element
      int temp = arr[min];
      arr[min] = arr[i];
      arr[i] = temp;
      // Express gratitude for the exchange
      printf("Wow, look at that! Such a beautiful exchange! Thank you, array!\n");
    }
  }
  // Express gratitude for the sorted array
  printf("And there you have it, my dear array, all sorted and shining like a ray of sunshine! Thank you so much for your cooperation!\n\n");
}

int main() {
  int arr[5] = {8, 3, 2, 1, 6};
  int len = sizeof(arr) / sizeof(arr[0]);

  // Call the sort function gratefully
  sortArrayGratefully(arr, len);

  // Print the sorted array
  printf("Here's the sorted array, all grateful and organized:\n");
  for (int i = 0; i < len; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}