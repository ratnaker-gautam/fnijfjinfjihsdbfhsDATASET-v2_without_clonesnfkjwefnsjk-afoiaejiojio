//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: imaginative
#include <stdio.h>

// Define the stock structure
typedef struct stock {
  char *name;
  double price;
  double change;
} Stock;

// Create an array of stocks
Stock stocks[] = {
  {"Apple", 120.00, 0.50},
  {"Microsoft", 100.00, -0.25},
  {"Google", 90.00, 0.75},
  {"Amazon", 80.00, 1.00},
  {"Tesla", 70.00, -0.50}
};

// Define the number of stocks
#define NUM_STOCKS (sizeof(stocks) / sizeof(Stock))  

// Print the stock information
void print_stock(Stock stock) {
  printf("%s: $%.2f (%.2f%%)\n", stock.name, stock.price, stock.change);
}

// Print the stock information for all stocks
void print_all_stocks() {
  for (int i = 0; i < NUM_STOCKS; i++) {
    print_stock(stocks[i]);
  }
}

// Get the stock with the highest price
Stock get_highest_priced_stock() {
  Stock highest_priced_stock = stocks[0];
  for (int i = 1; i < NUM_STOCKS; i++) {
    if (stocks[i].price > highest_priced_stock.price) {
      highest_priced_stock = stocks[i];
    }
  }
  return highest_priced_stock;
}

// Get the stock with the lowest price
Stock get_lowest_priced_stock() {
  Stock lowest_priced_stock = stocks[0];
  for (int i = 1; i < NUM_STOCKS; i++) {
    if (stocks[i].price < lowest_priced_stock.price) {
      lowest_priced_stock = stocks[i];
    }
  }
  return lowest_priced_stock;
}

// Get the average stock price
double get_average_stock_price() {
  double average_stock_price = 0.0;
  for (int i = 0; i < NUM_STOCKS; i++) {
    average_stock_price += stocks[i].price;
  }
  return average_stock_price / NUM_STOCKS;
}

// Get the total stock value
double get_total_stock_value() {
  double total_stock_value = 0.0;
  for (int i = 0; i < NUM_STOCKS; i++) {
    total_stock_value += stocks[i].price * 100;  // Assume we have 100 shares of each stock
  }
  return total_stock_value;
}

// Main function
int main() {
  // Print the stock information for all stocks
  printf("=== Current Stock Information ===\n");
  print_all_stocks();

  // Get and print the stock with the highest price
  Stock highest_priced_stock = get_highest_priced_stock();
  printf("\n=== Highest Priced Stock ===\n");
  print_stock(highest_priced_stock);

  // Get and print the stock with the lowest price
  Stock lowest_priced_stock = get_lowest_priced_stock();
  printf("\n=== Lowest Priced Stock ===\n");
  print_stock(lowest_priced_stock);

  // Get and print the average stock price
  double average_stock_price = get_average_stock_price();
  printf("\n=== Average Stock Price ===\n");
  printf("$%.2f\n", average_stock_price);

  // Get and print the total stock value
  double total_stock_value = get_total_stock_value();
  printf("\n=== Total Stock Value ===\n");
  printf("$%.2f\n", total_stock_value);

  return 0;
}