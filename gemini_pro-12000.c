//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TICKER_SIZE 20
#define MAX_TICKERS 100
#define MAX_HISTORY 1000

typedef struct {
  char ticker[TICKER_SIZE + 1];
  double price;
  double change;
} Stock;

typedef struct {
  Stock stocks[MAX_TICKERS];
  int num_stocks;
} Portfolio;

Portfolio portfolio;

void init_portfolio() {
  portfolio.num_stocks = 0;
}

void add_stock(char *ticker, double price) {
  if (portfolio.num_stocks == MAX_TICKERS) {
    printf("Error: Portfolio is full.\n");
    return;
  }

  strcpy(portfolio.stocks[portfolio.num_stocks].ticker, ticker);
  portfolio.stocks[portfolio.num_stocks].price = price;
  portfolio.stocks[portfolio.num_stocks].change = 0.0;
  portfolio.num_stocks++;
}

void print_portfolio() {
  printf("== Portfolio ==\n");
  for (int i = 0; i < portfolio.num_stocks; i++) {
    printf("%s: %.2f (%.2f%%)\n", portfolio.stocks[i].ticker, portfolio.stocks[i].price, portfolio.stocks[i].change);
  }
  printf("----------------\n");
}

void update_prices() {
  srand(time(NULL));

  for (int i = 0; i < portfolio.num_stocks; i++) {
    double change = ((double)rand() / RAND_MAX) * 0.1;
    if (rand() % 2 == 0) {
      change = -change;
    }
    portfolio.stocks[i].price += change;
    portfolio.stocks[i].change = change / portfolio.stocks[i].price * 100.0;
  }
}

void trade_stock(char *ticker, int shares) {
  int index = -1;
  for (int i = 0; i < portfolio.num_stocks; i++) {
    if (strcmp(portfolio.stocks[i].ticker, ticker) == 0) {
      index = i;
      break;
    }
  }

  if (index == -1) {
    printf("Error: Stock not found in portfolio.\n");
    return;
  }

  if (shares < 0) {
    printf("Error: Invalid number of shares.\n");
    return;
  }

  double price = portfolio.stocks[index].price;
  if (shares > 0) {
    portfolio.num_stocks++;
    strcpy(portfolio.stocks[portfolio.num_stocks].ticker, ticker);
    portfolio.stocks[portfolio.num_stocks].price = price;
    portfolio.stocks[portfolio.num_stocks].change = 0.0;
  } else {
    for (int i = index; i < portfolio.num_stocks - 1; i++) {
      portfolio.stocks[i] = portfolio.stocks[i + 1];
    }
    portfolio.num_stocks--;
  }
}

void main() {
  init_portfolio();

  add_stock("AAPL", 123.45);
  add_stock("GOOG", 876.54);
  add_stock("MSFT", 234.56);
  add_stock("AMZN", 1789.01);

  print_portfolio();

  update_prices();

  print_portfolio();

  trade_stock("GOOG", 10);  // Buy 10 shares of GOOG
  trade_stock("MSFT", -5);  // Sell 5 shares of MSFT

  print_portfolio();
}