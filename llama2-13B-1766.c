//LLAMA2-13B DATASET v1.0 Category: Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAX_NUMBER 1000000

// Complexity: O(n^2)
void print_triangle(int n) {
  if (n == 0) {
    printf("1\n");
    return;
  }

  for (int i = 1; i < n; i++) {
    for (int j = 1; j <= i; j++) {
      printf("%d ", j);
    }
    printf("\n");
  }
}

// Complexity: O(n)
int find_max(int arr[], int n) {
  int max = arr[0];
  for (int i = 1; i < n; i++) {
    if (arr[i] > max) {
      max = arr[i];
    }
  }
  return max;
}

int main() {
  srand(time(NULL));
  int n = (int)rand() % MAX_NUMBER + 1;
  int arr[n];
  for (int i = 0; i < n; i++) {
    arr[i] = (int)rand() % MAX_NUMBER + 1;
  }

  print_triangle(n);
  printf("\n");

  int max = find_max(arr, n);
  printf("Maximum value: %d\n", max);

  return 0;
}