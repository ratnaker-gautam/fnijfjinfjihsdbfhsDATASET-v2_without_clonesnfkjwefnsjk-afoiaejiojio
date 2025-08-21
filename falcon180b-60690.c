//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 10
#define MAX_VALUE 1000

int main() {
  int arr[SIZE];
  int sum = 0;
  int count = 0;
  int max_value = 0;
  int min_value = MAX_VALUE;
  int avg = 0;
  int i;
  
  srand(time(NULL));
  
  // Fill array with random numbers
  for (i = 0; i < SIZE; i++) {
    arr[i] = rand() % MAX_VALUE;
  }
  
  // Calculate sum of all elements in array
  for (i = 0; i < SIZE; i++) {
    sum += arr[i];
  }
  
  // Calculate average of all elements in array
  avg = sum / SIZE;
  
  // Find maximum and minimum values in array
  for (i = 0; i < SIZE; i++) {
    if (arr[i] > max_value) {
      max_value = arr[i];
    }
    
    if (arr[i] < min_value) {
      min_value = arr[i];
    }
  }
  
  // Print results
  printf("Sum: %d\n", sum);
  printf("Average: %d\n", avg);
  printf("Maximum: %d\n", max_value);
  printf("Minimum: %d\n", min_value);
  
  return 0;
}