//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a stock
typedef struct {
  char symbol[10];       // Stock symbol
  double price;          // Current price
  double change;         // Change since previous day
  double high;           // High price for the day
  double low;            // Low price for the day
  double open;           // Opening price for the day
  double volume;         // Volume of shares traded for the day
} Stock;

// Function to print the stock data
void printStock(Stock stock) {
  printf("%-10s $%.2f %.2f%% [%.2f, %.2f, %.2f] %d\n", stock.symbol, stock.price, stock.change,
         stock.high, stock.low, stock.open, (int)stock.volume);
}

// Function to compare two stocks by price
int comparePrice(const void *a, const void *b) {
  Stock *stockA = (Stock *)a;
  Stock *stockB = (Stock *)b;
  return stockA->price - stockB->price;
}

// Function to compare two stocks by change
int compareChange(const void *a, const void *b) {
  Stock *stockA = (Stock *)a;
  Stock *stockB = (Stock *)b;
  return stockA->change - stockB->change;
}

// Function to compare two stocks by volume
int compareVolume(const void *a, const void *b) {
  Stock *stockA = (Stock *)a;
  Stock *stockB = (Stock *)b;
  return stockA->volume - stockB->volume;
}

// Main function
int main() {
  // Array of stocks
  Stock stocks[] = {
    {"AAPL", 123.45, 1.23, 124.56, 122.34, 123.12, 1000000},
    {"GOOG", 987.65, 2.34, 990.12, 985.34, 986.78, 500000},
    {"AMZN", 2345.67, 3.45, 2350.12, 2340.34, 2342.78, 250000},
    {"FB", 189.12, 4.56, 190.34, 188.56, 189.23, 1500000},
    {"NFLX", 123.45, 5.67, 124.56, 122.34, 123.12, 100000},
  };

  // Print the unsorted stocks
  printf("Unsorted stocks:\n");
  for (int i = 0; i < 5; i++) {
    printStock(stocks[i]);
  }

  // Sort the stocks by price
  qsort(stocks, 5, sizeof(Stock), comparePrice);

  // Print the stocks sorted by price
  printf("\nStocks sorted by price:\n");
  for (int i = 0; i < 5; i++) {
    printStock(stocks[i]);
  }

  // Sort the stocks by change
  qsort(stocks, 5, sizeof(Stock), compareChange);

  // Print the stocks sorted by change
  printf("\nStocks sorted by change:\n");
  for (int i = 0; i < 5; i++) {
    printStock(stocks[i]);
  }

  // Sort the stocks by volume
  qsort(stocks, 5, sizeof(Stock), compareVolume);

  // Print the stocks sorted by volume
  printf("\nStocks sorted by volume:\n");
  for (int i = 0; i < 5; i++) {
    printStock(stocks[i]);
  }

  return 0;
}