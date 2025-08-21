//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Max number of stocks
#define MAX_STOCKS 10

// Stock structure
typedef struct {
  char *name;
  double price;
  double change;
} Stock;

// Print stock information
void print_stock(Stock *stock) {
  printf("%s: $%.2f (%.2f%%)\n", stock->name, stock->price, stock->change);
}

// Generate random stock data
void generate_stock_data(Stock *stocks, int num_stocks) {
  for (int i = 0; i < num_stocks; i++) {
    stocks[i].name = malloc(10);
    sprintf(stocks[i].name, "Stock %d", i + 1);
    stocks[i].price = (double)rand() / RAND_MAX * 100;
    stocks[i].change = (double)rand() / RAND_MAX * 20 - 10;
  }
}

// Free stock data
void free_stock_data(Stock *stocks, int num_stocks) {
  for (int i = 0; i < num_stocks; i++) {
    free(stocks[i].name);
  }
}

// Main function
int main() {
  // Set random seed
  srand(time(NULL));

  // Create array of stocks
  Stock stocks[MAX_STOCKS];

  // Generate random stock data
  generate_stock_data(stocks, MAX_STOCKS);

  // Print stock information
  printf("Current Stock Prices:\n");
  for (int i = 0; i < MAX_STOCKS; i++) {
    print_stock(&stocks[i]);
  }

  // Free stock data
  free_stock_data(stocks, MAX_STOCKS);

  return 0;
}