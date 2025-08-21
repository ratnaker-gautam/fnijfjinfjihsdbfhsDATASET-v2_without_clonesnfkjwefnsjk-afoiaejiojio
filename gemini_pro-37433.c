//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Stock market tracker in a cheerful style!

// Define the number of stocks we're tracking
#define NUM_STOCKS 5

// Define the stock struct
typedef struct {
  char *name;
  double price;
  double change;
} Stock;

// Create an array of stocks
Stock stocks[NUM_STOCKS] = {
  { "Apple", 120.00, 0.50 },
  { "Google", 850.00, -1.50 },
  { "Microsoft", 200.00, 0.75 },
  { "Amazon", 1500.00, 2.00 },
  { "Tesla", 700.00, -0.25 }
};

// Print the stock market tracker
void print_tracker() {
  printf("=================================\n");
  printf("** Stock Market Tracker **\n");
  printf("=================================\n");

  for (int i = 0; i < NUM_STOCKS; i++) {
    printf("%s: $%.2f (%.2f%%)\n", stocks[i].name, stocks[i].price, stocks[i].change);
  }

  printf("=================================\n");
}

// Update the stock prices
void update_prices() {
  // Seed the random number generator
  srand(time(NULL));

  // Update each stock price
  for (int i = 0; i < NUM_STOCKS; i++) {
    // Generate a random change in price
    double change = ((double)rand() / RAND_MAX) * 2.0 - 1.0;

    // Apply the change to the stock price
    stocks[i].price += stocks[i].price * change;

    // Update the stock change
    stocks[i].change = change * 100.0;
  }
}

// Main function
int main() {
  // Print the initial stock market tracker
  print_tracker();

  // Update the stock prices a few times
  for (int i = 0; i < 5; i++) {
    update_prices();
    print_tracker();
  }

  return 0;
}