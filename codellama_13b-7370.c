//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_PRICE_SIZE 10

typedef struct {
  char ticker[MAX_PRICE_SIZE];
  float price;
} Stock;

void print_stock_price(Stock* stock) {
  printf("%s: $%.2f\n", stock->ticker, stock->price);
}

void print_stock_prices(Stock* stocks, int num_stocks) {
  for (int i = 0; i < num_stocks; i++) {
    print_stock_price(&stocks[i]);
  }
}

void update_stock_price(Stock* stock, float new_price) {
  stock->price = new_price;
}

void update_stock_prices(Stock* stocks, int num_stocks, float new_price) {
  for (int i = 0; i < num_stocks; i++) {
    update_stock_price(&stocks[i], new_price);
  }
}

int main() {
  Stock stocks[MAX_STOCKS] = {
    {"AAPL", 123.45},
    {"GOOG", 987.65},
    {"AMZN", 432.10},
    {"FB", 213.45},
    {"TSLA", 1000.00}
  };

  int num_stocks = sizeof(stocks) / sizeof(Stock);

  print_stock_prices(stocks, num_stocks);

  update_stock_prices(stocks, num_stocks, 123.45);

  print_stock_prices(stocks, num_stocks);

  return 0;
}