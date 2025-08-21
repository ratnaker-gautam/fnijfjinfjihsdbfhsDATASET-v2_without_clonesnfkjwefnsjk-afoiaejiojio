//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Whoa, hold on there! What's this? A stock market tracker? Well, buckle up, trader, because this baby's about to take you on a wild ride through the market maze!

// First, let's make a company with a stock symbol.
typedef struct {
  char symbol[5];  // Five characters should be enough for any stock ticker, right?
  double price;     // The current stock price. Watch this fluctuate like a roller coaster!
} Company;

// Now, let's create a list of all the companies we're tracking.
Company companies[] = {
  {"AAPL", 150.0},
  {"MSFT", 200.0},
  {"GOOG", 250.0},
  {"AMZN", 300.0},
  {"TSLA", 400.0},
};

// And now, the main event! Let's simulate the stock market by randomly changing the stock prices.
void simulate_market(Company companies[], int num_companies) {
  int i;
  srand(time(NULL));  // Seed the random number generator.

  // For each company, let's give it a random price change.
  for (i = 0; i < num_companies; i++) {
    double change = (double)(rand() % 100) / 100.0;  // A random change between 0 and 1.
    if (rand() % 2 == 0) {
      companies[i].price += change;  // Randomly increase the price.
    } else {
      companies[i].price -= change;  // Or randomly decrease it.
    }
  }
}

int main() {
  int num_companies = sizeof(companies) / sizeof(Company);  // Get the number of companies.

  // Time to print the initial stock prices.
  printf("Initial Stock Prices:\n");
  for (int i = 0; i < num_companies; i++) {
    printf("%s: $%.2f\n", companies[i].symbol, companies[i].price);
  }

  // Let's simulate the market a few times.
  for (int i = 0; i < 10; i++) {
    simulate_market(companies, num_companies);  // Simulate the market changes.

    // And print the updated stock prices.
    printf("\nStock Prices After Simulation %d:\n", i + 1);
    for (int j = 0; j < num_companies; j++) {
      printf("%s: $%.2f\n", companies[j].symbol, companies[j].price);
    }
  }

  return 0;
}