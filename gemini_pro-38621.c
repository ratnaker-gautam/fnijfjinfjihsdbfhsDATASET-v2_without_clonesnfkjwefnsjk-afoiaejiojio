//GEMINI-pro DATASET v1.0 Category: Educational ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Initialize the random number generator with a seed based on the current time
  srand(time(NULL));

  // Declare an array of 100 integers
  int numbers[100];
  
  // Now comes a funny way of telling that we'll fill in the array with random numbers
  printf("Here's a grand parade of 100 random numbers, marching right into our array!\n");

  // Fill the array with random numbers
  for (int i = 0; i < 100; i++) {
    // Generate a random number between 1 and 100
    numbers[i] = rand() % 100 + 1;
  }

  // Now, let's sort these numbers like a bunch of disciplined soldiers!
  printf("Sorting these numbers, one by one, into their proper places...\n");

  // Sort the array in ascending order
  for (int i = 0; i < 100; i++) {
    for (int j = i + 1; j < 100; j++) {
      if (numbers[i] > numbers[j]) {
        // Swap the elements at indices i and j
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
      }
    }
  }

  // Time to display the sorted array in all its glory!
  printf("Ta-da! Behold, the sorted array, standing tall and proud:\n");

  // Print the sorted array
  for (int i = 0; i < 100; i++) {
    printf("%d ", numbers[i]);
  }

  printf("\n\n");

  // Now, let's find the average of these numbers, shall we?
  printf("Calculating the average, the heart and soul of our numbers...\n");

  // Calculate the sum of the numbers
  int sum = 0;
  for (int i = 0; i < 100; i++) {
    sum += numbers[i];
  }

  // Calculate the average
  double average = (double)sum / 100;

  // Announcing the average with a touch of flair!
  printf("And the grand finale! The average of our 100 numbers is... drumroll please...\n");
  printf("%.2f\n", average);

  printf("\nHope you enjoyed this numerical extravaganza! See you next time for more number-crunching fun!\n");

  return 0;
}