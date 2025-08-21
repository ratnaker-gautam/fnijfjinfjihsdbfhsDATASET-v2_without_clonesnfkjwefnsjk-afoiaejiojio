//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: sophisticated
#include <stdio.h>

int main() {
  // Initialize an array of integers with the squares of the first 10 natural numbers.
  int squares[10] = {1, 4, 9, 16, 25, 36, 49, 64, 81, 100};

  // Create a pointer to the array and calculate the address of the first element.
  int *ptr = squares;
  int *start_address = &squares[0];

  // Iterate through the array using the pointer and dereferencing to print the values.
  printf("Array elements using pointer notation:\n");
  for (int i = 0; i < 10; i++) {
    printf("%d ", *ptr++);
  }

  // Reset the pointer to the start of the array.
  ptr = start_address;

  // Calculate the sum of the array elements using pointer arithmetic.
  int sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += *(ptr + i);
  }

  // Print the sum of the array elements.
  printf("\nSum of array elements using pointer arithmetic: %d\n", sum);

  // Find the maximum element in the array using pointer arithmetic.
  int max = *ptr;
  for (int i = 1; i < 10; i++) {
    if (*(ptr + i) > max) {
      max = *(ptr + i);
    }
  }

  // Print the maximum element in the array.
  printf("Maximum element in the array using pointer arithmetic: %d\n", max);

  // Swap the first and last elements of the array using pointer arithmetic.
  int temp = *ptr;
  *(ptr) = *(ptr + 9);
  *(ptr + 9) = temp;

  // Print the array elements after swapping.
  printf("\nArray elements after swapping using pointer arithmetic:\n");
  for (int i = 0; i < 10; i++) {
    printf("%d ", squares[i]);
  }

  // Reverse the order of the array elements using pointer arithmetic.
  for (int i = 0; i < 5; i++) {
    int temp = *(ptr + i);
    *(ptr + i) = *(ptr + 9 - i);
    *(ptr + 9 - i) = temp;
  }

  // Print the reversed array elements.
  printf("\nArray elements in reverse order using pointer arithmetic:\n");
  for (int i = 0; i < 10; i++) {
    printf("%d ", squares[i]);
  }

  return 0;
}