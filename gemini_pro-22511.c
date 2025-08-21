//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of dice to roll
#define NUM_DICE 5

// Define the number of sides on each die
#define SIDES_PER_DIE 6

// Generate random numbers
// function to generate random numbers for dice
int roll_die() {
  return 1 + (rand() % SIDES_PER_DIE);
}

// function to roll dice
int *roll_dice(int num_dice) {
  int *rolls = malloc(sizeof(int) * num_dice);
  if (!rolls) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < num_dice; i++) {
    rolls[i] = roll_die();
  }
  return rolls;
}

// function to generate the output of each dice rolled
void print_dice_rolls(int *rolls, int num_dice) {
  for (int i = 0; i < num_dice; i++) {
    printf("Die %d: %d\n", i + 1, rolls[i]);
  }
}

// function to free up the memory
void free_rolls(int *rolls) {
  free(rolls);
}

// function to play the game
int play_game() {
  // Seed the random number generator
  srand(time(NULL));

  // Roll the dice
  int *rolls = roll_dice(NUM_DICE);

  // Print the results
  print_dice_rolls(rolls, NUM_DICE);

  // Free the memory
  free_rolls(rolls);

  return 0;
}

// function to run the program
int main() {
  // Play the game
  play_game();

  return 0;
}