//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_Stocks 10

struct Stock {
  char name[20];
  double price;
  int quantity;
  double total_value;
};

void update_stock_prices(struct Stock *stocks) {
  for (int i = 0; i < MAX_Stocks; i++) {
    stocks[i].price = rand() % 1000;
  }
}

void calculate_total_value(struct Stock *stocks) {
  for (int i = 0; i < MAX_Stocks; i++) {
    stocks[i].total_value = stocks[i].price * stocks[i].quantity;
  }
}

void display_stocks(struct Stock *stocks) {
  for (int i = 0; i < MAX_Stocks; i++) {
    printf("%s: %.2lf, Qty: %d, Total Value: %.2lf\n", stocks[i].name, stocks[i].price, stocks[i].quantity, stocks[i].total_value);
  }
}

int main() {
  struct Stock stocks[MAX_Stocks];

  // Initialize the stocks
  for (int i = 0; i < MAX_Stocks; i++) {
    strcpy(stocks[i].name, "Stock #");
    stocks[i].price = 0.0;
    stocks[i].quantity = 0;
    stocks[i].total_value = 0.0;
  }

  // Update the stock prices
  update_stock_prices(stocks);

  // Calculate the total value
  calculate_total_value(stocks);

  // Display the stocks
  display_stocks(stocks);

  return 0;
}