//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: excited
#include <stdio.h>
#include <stdlib.h>

// Function to compress data using the Excited Compression Algorithm
void excitedCompress(int arr[], int n) {
  int i, j, k, temp;
  int excited = 0;

  // Step 1: Find the first run of consecutive duplicates
  for (i = 0; i < n - 1; i++) {
    if (arr[i] == arr[i + 1]) {
      excited = 1;
      break;
    }
  }

  // Step 2: Compress the duplicates into a single value
  if (excited) {
    for (i = 0; i < n - 1; i++) {
      if (arr[i] == arr[i + 1]) {
        temp = arr[i];
        for (j = i + 1; j < n; j++) {
          if (arr[j] != temp) break;
          arr[j] = temp;
        }
      }
    }
  }

  // Step 3: Repeat steps 1 and 2 until no more duplicates are found
  while (excited) {
    excited = 0;
    for (i = 0; i < n - 1; i++) {
      if (arr[i] == arr[i + 1]) {
        excited = 1;
        break;
      }
    }
    if (excited) {
      for (i = 0; i < n - 1; i++) {
        if (arr[i] == arr[i + 1]) {
          temp = arr[i];
          for (j = i + 1; j < n; j++) {
            if (arr[j] != temp) break;
            arr[j] = temp;
          }
        }
      }
    }
  }
}

// Example usage
int main() {
  int arr[5] = {1, 2, 2, 3, 3};
  int n = sizeof(arr) / sizeof(arr[0]);
  excitedCompress(arr, n);
  printf("Compressed array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
  return 0;
}