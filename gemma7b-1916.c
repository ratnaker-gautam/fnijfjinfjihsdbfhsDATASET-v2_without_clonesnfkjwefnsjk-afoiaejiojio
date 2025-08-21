//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define NUM_STOCK 10

struct Stock {
  char name[20];
  int currentPrice;
  int previousPrice;
  double change;
  double percentageChange;
};

void calculateStockChanges(struct Stock* stocks) {
  for (int i = 0; i < NUM_STOCK; i++) {
    stocks[i].change = stocks[i].currentPrice - stocks[i].previousPrice;
    stocks[i].percentageChange = (stocks[i].change / stocks[i].previousPrice) * 100;
  }
}

void displayStockChanges(struct Stock* stocks) {
  for (int i = 0; i < NUM_STOCK; i++) {
    printf("%s: ", stocks[i].name);
    printf("Current Price: %d, ", stocks[i].currentPrice);
    printf("Previous Price: %d, ", stocks[i].previousPrice);
    printf("Change: %d, ", stocks[i].change);
    printf("Percentage Change: %.2lf%% \n", stocks[i].percentageChange);
  }
}

int main() {
  struct Stock stocks[NUM_STOCK];

  // Initialize the stocks
  for (int i = 0; i < NUM_STOCK; i++) {
    stocks[i].name[0] = '\0';
    stocks[i].currentPrice = 0;
    stocks[i].previousPrice = 0;
    stocks[i].change = 0;
    stocks[i].percentageChange = 0;
  }

  // Calculate the stock changes
  calculateStockChanges(stocks);

  // Display the stock changes
  displayStockChanges(stocks);

  return 0;
}