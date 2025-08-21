//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_Stocks 10

typedef struct Stock {
  char name[20];
  double price;
  double change;
  double previousClose;
} Stock;

Stock stocks[MAX_Stocks];

void initializeStocks() {
  for (int i = 0; i < MAX_Stocks; i++) {
    stocks[i].name[0] = '\0';
    stocks[i].price = 0.0;
    stocks[i].change = 0.0;
    stocks[i].previousClose = 0.0;
  }
}

void updateStock(char *name, double price, double change) {
  for (int i = 0; i < MAX_Stocks; i++) {
    if (strcmp(stocks[i].name, name) == 0) {
      stocks[i].price = price;
      stocks[i].change = change;
      stocks[i].previousClose = price;
      return;
    }
  }
  // Stock not found, add new one
  for (int i = 0; i < MAX_Stocks; i++) {
    if (stocks[i].name[0] == '\0') {
      strcpy(stocks[i].name, name);
      stocks[i].price = price;
      stocks[i].change = change;
      stocks[i].previousClose = price;
      return;
    }
  }
  // All stocks full, error
  printf("Error: Stock list is full.\n");
}

int main() {
  initializeStocks();

  // Update stock prices
  updateStock("Apple", 150.0, 2.5);
  updateStock("Microsoft", 200.0, -1.2);
  updateStock("Amazon", 120.0, 0.8);

  // Print stock information
  for (int i = 0; i < MAX_Stocks; i++) {
    if (stocks[i].name[0] != '\0') {
      printf("Name: %s, Price: %.2lf, Change: %.2lf, Previous Close: %.2lf\n", stocks[i].name, stocks[i].price, stocks[i].change, stocks[i].previousClose);
    }
  }

  return 0;
}