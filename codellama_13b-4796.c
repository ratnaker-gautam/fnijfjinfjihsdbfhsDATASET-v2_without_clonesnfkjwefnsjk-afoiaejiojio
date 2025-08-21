//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: light-weight
/*
 * Stock Market Tracker
 *
 * A light-weight program to track stock prices and provide real-time updates
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store stock information
typedef struct {
  char name[30];
  float price;
} Stock;

// Function to display stock information
void display_stock(Stock stock) {
  printf("Stock: %s\n", stock.name);
  printf("Price: $%.2f\n", stock.price);
}

// Function to update stock price
void update_stock(Stock *stock, float price) {
  stock->price = price;
}

int main() {
  // Initialize stock information
  Stock stocks[3] = {
    {"Apple", 120.50},
    {"Microsoft", 100.25},
    {"Google", 90.10}
  };

  // Display initial stock prices
  printf("Initial stock prices:\n");
  for (int i = 0; i < 3; i++) {
    display_stock(stocks[i]);
  }

  // Update stock prices
  update_stock(&stocks[0], 125.00);
  update_stock(&stocks[1], 110.00);
  update_stock(&stocks[2], 95.00);

  // Display updated stock prices
  printf("\nUpdated stock prices:\n");
  for (int i = 0; i < 3; i++) {
    display_stock(stocks[i]);
  }

  return 0;
}