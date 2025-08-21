//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of dice to roll
#define NUM_DICE 5

// Define the number of sides on each die
#define NUM_SIDES 6

// Declare the array to store the dice rolls
int dice[NUM_DICE];

// Function to roll the dice
void roll_dice() {
  // Initialize the random number generator
  srand(time(NULL));

  // Roll each die and store the result in the array
  for (int i = 0; i < NUM_DICE; i++) {
    dice[i] = rand() % NUM_SIDES + 1;
  }
}

// Function to print the dice rolls
void print_dice() {
  // Print the dice rolls to the console
  printf("Dice rolls: ");
  for (int i = 0; i < NUM_DICE; i++) {
    printf("%d ", dice[i]);
  }
  printf("\n");
}

// Function to calculate the sum of the dice rolls
int sum_dice() {
  // Calculate the sum of the dice rolls
  int sum = 0;
  for (int i = 0; i < NUM_DICE; i++) {
    sum += dice[i];
  }

  // Return the sum
  return sum;
}

// Function to calculate the average of the dice rolls
float avg_dice() {
  // Calculate the average of the dice rolls
  float avg = (float)sum_dice() / NUM_DICE;

  // Return the average
  return avg;
}

// Function to print the statistics of the dice rolls
void print_stats() {
  // Print the statistics of the dice rolls to the console
  printf("Statistics:\n");
  printf("Sum: %d\n", sum_dice());
  printf("Average: %.2f\n", avg_dice());
}

// Main function
int main() {
  // Roll the dice
  roll_dice();

  // Print the dice rolls
  print_dice();

  // Calculate and print the statistics of the dice rolls
  print_stats();

  return 0;
}