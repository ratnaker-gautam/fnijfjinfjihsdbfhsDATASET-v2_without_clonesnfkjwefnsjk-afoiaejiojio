//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCK_NUM 10
#define STOCK_NAME_LEN 20

typedef struct Stock {
  char name[STOCK_NAME_LEN];
  double currentPrice;
  double previousPrice;
  int quantity;
} Stock;

void updateStock(Stock *stock, double newPrice) {
  stock->previousPrice = stock->currentPrice;
  stock->currentPrice = newPrice;
}

void printStock(Stock *stock) {
  printf("Name: %s\n", stock->name);
  printf("Current Price: %.2lf\n", stock->currentPrice);
  printf("Previous Price: %.2lf\n", stock->previousPrice);
  printf("Quantity: %d\n", stock->quantity);
  printf("\n");
}

int main() {
  Stock stocks[MAX_STOCK_NUM];

  // Initialize the stocks
  for (int i = 0; i < MAX_STOCK_NUM; i++) {
    stocks[i].name[0] = '\0';
    stocks[i].currentPrice = 0.0;
    stocks[i].previousPrice = 0.0;
    stocks[i].quantity = 0;
  }

  // Update the stock prices
  updateStock(&stocks[0], 100.0);
  updateStock(&stocks[1], 200.0);
  updateStock(&stocks[2], 300.0);

  // Print the stock information
  printStock(&stocks[0]);
  printStock(&stocks[1]);
  printStock(&stocks[2]);

  return 0;
}