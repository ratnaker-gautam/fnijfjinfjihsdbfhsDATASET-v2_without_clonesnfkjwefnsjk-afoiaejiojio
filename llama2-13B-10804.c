//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: excited
// 🔥 Sorting like a BOSS! 🔥

#include <stdio.h>
#include <stdlib.h>

#define MAX_ARRAY_SIZE 100

// 👀 struct to hold our array of integers
struct IntArray {
  int *arr;
  size_t size;
};

// 💥 Function to sort our array of integers
void sortIntArray(struct IntArray *array) {
  // 🔍 Quick check to make sure our array is not empty
  if (array->size > 0) {
    // 🤔 Base case: if our array has only one element, we're done!
    if (array->size == 1) {
      return;
    }

    // 📦 Swap the first and last elements of our array
    int temp = array->arr[0];
    array->arr[0] = array->arr[array->size - 1];
    array->arr[array->size - 1] = temp;

    // 👀 Recursively sort the rest of our array
    sortIntArray(array);
  }
}

// 👩‍💻 Main function to test our sorting skills
int main() {
  // 🤔 Create an array of integers to sort
  struct IntArray array = {
    .arr = (int[]){1, 2, 3, 4, 5, 6, 7, 8, 9, 10},
    .size = 10
  };

  // 🔥 Sort our array of integers using our sortIntArray function
  sortIntArray(&array);

  // 👀 Print our sorted array of integers
  printf("Sorted array: \n");
  for (size_t i = 0; i < array.size; i++) {
    printf("%d ", array.arr[i]);
  }

  return 0;
}