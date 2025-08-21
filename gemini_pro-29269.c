//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: Linus Torvalds
// Linus Torvalds style: "talk is cheap, show me the code!"

// A simple C program to find the minimum number of coins to make change for a given amount of money using greedy algorithms

#include <stdio.h>

// An array of the different coin denominations
int coins[] = {1, 5, 10, 25, 50, 100};
// The number of different coin denominations
int num_coins = sizeof(coins) / sizeof(int);

// A function to find the minimum number of coins to make change for a given amount of money
int make_change(int amount) {
  // The number of coins needed
  int num_coins_needed = 0;

  // Loop through the coin denominations in reverse order
  for (int i = num_coins - 1; i >= 0; i--) {
    // While the amount is greater than or equal to the current coin denomination
    while (amount >= coins[i]) {
      // Add the current coin denomination to the number of coins needed
      num_coins_needed++;
      // Subtract the current coin denomination from the amount
      amount -= coins[i];
    }
  }

  // Return the number of coins needed
  return num_coins_needed;
}

// A function to test the make_change function
void test_make_change() {
  // An array of the amounts of money to test
  int amounts[] = {1, 5, 10, 25, 50, 100, 125, 150, 175, 200};
  // The number of amounts of money to test
  int num_amounts = sizeof(amounts) / sizeof(int);

  // Loop through the amounts of money
  for (int i = 0; i < num_amounts; i++) {
    // Find the minimum number of coins to make change for the current amount of money
    int num_coins_needed = make_change(amounts[i]);

    // Print the amount of money and the minimum number of coins needed
    printf("Amount: %d, Minimum number of coins needed: %d\n", amounts[i], num_coins_needed);
  }
}

// The main function
int main() {
  // Test the make_change function
  test_make_change();

  // Return 0
  return 0;
}