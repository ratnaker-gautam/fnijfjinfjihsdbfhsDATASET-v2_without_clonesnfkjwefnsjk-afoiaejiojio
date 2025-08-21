//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of dice and the number of sides per die
#define NUM_DICE 2
#define NUM_SIDES 6

// Function to roll a single die
int roll_die() {
  // Generate a random number between 1 and the number of sides
  int roll = rand() % NUM_SIDES + 1;

  // Return the roll
  return roll;
}

// Function to roll multiple dice
void roll_dice(int* rolls) {
  // Roll each die and store the result in the array
  for (int i = 0; i < NUM_DICE; i++) {
    rolls[i] = roll_die();
  }
}

// Function to print the results of a dice roll
void print_dice_roll(int* rolls) {
  // Print the results
  printf("You rolled: ");
  for (int i = 0; i < NUM_DICE; i++) {
    printf("%d ", rolls[i]);
  }
  printf("\n");
}

// Function to get the total of a dice roll
int get_dice_total(int* rolls) {
  // Calculate the total
  int total = 0;
  for (int i = 0; i < NUM_DICE; i++) {
    total += rolls[i];
  }

  // Return the total
  return total;
}

// Function to play a game of dice
void play_dice_game() {
  // Initialize the random number generator
  srand(time(NULL));

  // Array to store the dice rolls
  int rolls[NUM_DICE];

  // Roll the dice
  roll_dice(rolls);

  // Print the results
  print_dice_roll(rolls);

  // Get the total
  int total = get_dice_total(rolls);

  // Print the total
  printf("Total: %d\n", total);
}

// Main function
int main() {
  // Play the game of dice
  play_dice_game();

  return 0;
}