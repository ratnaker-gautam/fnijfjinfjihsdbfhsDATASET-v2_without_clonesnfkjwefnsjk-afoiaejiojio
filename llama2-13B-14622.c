//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10

void init_array(int arr[ARRAY_SIZE]) {
  int i;
  for (i = 0; i < ARRAY_SIZE; i++) {
    arr[i] = i * 2 + 1;
  }
}

void print_array(int arr[ARRAY_SIZE]) {
  int i;
  for (i = 0; i < ARRAY_SIZE; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  int arr[ARRAY_SIZE];
  init_array(arr);

  // Generate a random number between 1 and 10
  int random_number = (int)time(NULL) % 10 + 1;

  // Find the position of the random number in the array
  int position = -1;
  int i;
  for (i = 0; i < ARRAY_SIZE; i++) {
    if (arr[i] == random_number) {
      position = i;
      break;
    }
  }

  // If the random number is not found, print an error message
  if (position == -1) {
    printf("Error: Random number not found in the array!\n");
    return 1;
  }

  // Swap the random number with the first element of the array
  int temp = arr[0];
  arr[0] = random_number;
  arr[position] = temp;

  // Print the modified array
  print_array(arr);

  return 0;
}