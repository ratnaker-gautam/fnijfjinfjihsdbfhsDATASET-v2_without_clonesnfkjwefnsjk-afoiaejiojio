//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_Stocks 10

typedef struct Stock {
  char name[20];
  double currentPrice;
  double previousPrice;
  double change;
} Stock;

Stock stocks[MAX_Stocks];

void updateStock(char *name, double price) {
  for (int i = 0; i < MAX_Stocks; i++) {
    if (strcmp(stocks[i].name, name) == 0) {
      stocks[i].currentPrice = price;
      stocks[i].previousPrice = stocks[i].currentPrice;
      stocks[i].change = (stocks[i].currentPrice - stocks[i].previousPrice) / stocks[i].previousPrice * 100;
      return;
    }
  }
  // Stock not found, add new stock
  for (int i = 0; i < MAX_Stocks; i++) {
    if (stocks[i].name[0] == '\0') {
      strcpy(stocks[i].name, name);
      stocks[i].currentPrice = price;
      stocks[i].previousPrice = stocks[i].currentPrice;
      stocks[i].change = 0;
      return;
    }
  }
  // All stocks full, error
  printf("Error: No more space for stocks.\n");
}

int main() {
  // Initialize stocks
  for (int i = 0; i < MAX_Stocks; i++) {
    stocks[i].name[0] = '\0';
    stocks[i].currentPrice = 0.0;
    stocks[i].previousPrice = 0.0;
    stocks[i].change = 0.0;
  }

  // Update stock prices
  updateStock("Apple", 150.0);
  updateStock("Microsoft", 200.0);
  updateStock("Amazon", 120.0);

  // Print stock prices
  for (int i = 0; i < MAX_Stocks; i++) {
    if (stocks[i].name[0] != '\0') {
      printf("%s: %.2f, %.2f, %.2f%\n", stocks[i].name, stocks[i].currentPrice, stocks[i].previousPrice, stocks[i].change);
    }
  }

  return 0;
}