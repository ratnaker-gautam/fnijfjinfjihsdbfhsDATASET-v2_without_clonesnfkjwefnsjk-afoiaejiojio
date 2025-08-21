//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the number of simulations to run
#define NUM_SIMULATIONS 100000

// Create a bingo card
int card[CARD_SIZE][CARD_SIZE];

// Create an array to store the drawn balls
int drawn_balls[NUM_BALLS];

// Function to generate a random number between 1 and 75
int get_random_number() {
  return rand() % 75 + 1;
}

// Function to mark a number on the bingo card
void mark_number(int number) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// Function to check if the bingo card has won
int check_win() {
  // Check for horizontal wins
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for vertical wins
  for (int j = 0; j < CARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for diagonal wins
  int count_left_to_right = 0;
  int count_right_to_left = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == -1) {
      count_left_to_right++;
    }
    if (card[i][CARD_SIZE - 1 - i] == -1) {
      count_right_to_left++;
    }
  }
  if (count_left_to_right == CARD_SIZE || count_right_to_left == CARD_SIZE) {
    return 1;
  }

  // Return 0 if no win
  return 0;
}

// Function to simulate a bingo game
int simulate_game() {
  // Reset the bingo card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = get_random_number();
    }
  }

  // Reset the drawn balls array
  for (int i = 0; i < NUM_BALLS; i++) {
    drawn_balls[i] = 0;
  }

  // Draw balls until a winner is found
  int num_draws = 0;
  while (1) {
    // Get a random number
    int number = get_random_number();

    // Mark the number on the bingo card
    mark_number(number);

    // Add the number to the drawn balls array
    drawn_balls[number - 1]++;

    // Check if the bingo card has won
    if (check_win()) {
      return num_draws;
    }

    // Increment the number of draws
    num_draws++;
  }
}

// Function to calculate the average number of draws to win
double calculate_average_draws() {
  // Simulate the game multiple times
  int total_draws = 0;
  for (int i = 0; i < NUM_SIMULATIONS; i++) {
    total_draws += simulate_game();
  }

  // Calculate the average number of draws
  double average_draws = (double)total_draws / NUM_SIMULATIONS;

  return average_draws;
}

// Function to print the results of the simulation
void print_results(double average_draws) {
  printf("Average number of draws to win: %.2f\n", average_draws);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Calculate the average number of draws to win
  double average_draws = calculate_average_draws();

  // Print the results of the simulation
  print_results(average_draws);

  return 0;
}