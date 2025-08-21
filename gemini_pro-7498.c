//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to represent a stock
typedef struct {
  char symbol[10];
  float price;
  float change;
} Stock;

// Function to print a stock
void printStock(Stock s) {
  printf("%s $%.2f (", s.symbol, s.price);
  if (s.change >= 0) {
    printf("+");
  }
  printf("%.2f%%)\n", s.change);
}

// Function to generate a random stock price
float generatePrice() {
  return (float)(rand() % 1000 + 1) / 100.0;
}

// Function to generate a random stock change
float generateChange() {
  return (float)(rand() % 100 - 50) / 100.0;
}

// Function to generate a random stock
Stock generateStock() {
  Stock s;
  strcpy(s.symbol, "ABCD");
  s.price = generatePrice();
  s.change = generateChange();
  return s;
}

// Main function
int main() {
  // Set random seed
  srand(time(NULL));

  // Initialize array of stocks
  Stock stocks[10];

  // Generate random stocks
  for (int i = 0; i < 10; i++) {
    stocks[i] = generateStock();
  }

  // Print stock prices
  printf("Stock Market Tracker\n");
  for (int i = 0; i < 10; i++) {
    printStock(stocks[i]);
  }

  return 0;
}