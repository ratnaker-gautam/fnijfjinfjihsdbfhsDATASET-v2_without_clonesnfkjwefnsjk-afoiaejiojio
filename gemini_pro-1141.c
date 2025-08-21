//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of coins
#define NUM_COINS 6

// Define the denominations of the coins
int denominations[] = {1, 5, 10, 25, 50, 100};

// Function to calculate the minimum number of coins needed to make change for a given amount
int min_coins(int amount) {
  // Initialize the number of coins to 0
  int num_coins = 0;

  // Iterate over the denominations of the coins
  for (int i = NUM_COINS - 1; i >= 0; i--) {
    // While the amount is greater than or equal to the current denomination
    while (amount >= denominations[i]) {
      // Add the current denomination to the total number of coins
      num_coins++;

      // Subtract the current denomination from the amount
      amount -= denominations[i];
    }
  }

  // Return the total number of coins
  return num_coins;
}

// Function to generate a random amount of change
int generate_random_amount() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random amount of change between 1 and 100 cents
  int amount = rand() % 100 + 1;

  // Return the amount of change
  return amount;
}

// Main function
int main() {
  // Generate a random amount of change
  int amount = generate_random_amount();

  // Calculate the minimum number of coins needed to make change for the amount
  int num_coins = min_coins(amount);

  // Print the amount of change and the minimum number of coins
  printf("Amount: %d cents\n", amount);
  printf("Minimum number of coins: %d\n", num_coins);

  return 0;
}