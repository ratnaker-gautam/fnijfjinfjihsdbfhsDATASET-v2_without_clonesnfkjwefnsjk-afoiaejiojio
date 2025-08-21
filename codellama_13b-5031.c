//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: immersive
/*
 * stock_tracker.c
 *
 * A simple stock market tracker program written in C.
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TICKERS 100
#define MAX_STOCKS 10

struct stock {
  char ticker[10];
  double price;
};

struct stock_tracker {
  int num_tickers;
  struct stock stocks[MAX_STOCKS];
};

void print_stock_tracker(struct stock_tracker* tracker) {
  printf("Stock Tracker\n");
  printf("------------\n");
  for (int i = 0; i < tracker->num_tickers; i++) {
    printf("%s: $%.2f\n", tracker->stocks[i].ticker, tracker->stocks[i].price);
  }
}

void add_stock(struct stock_tracker* tracker, const char* ticker, double price) {
  if (tracker->num_tickers == MAX_STOCKS) {
    printf("Maximum number of stocks reached.\n");
    return;
  }
  struct stock* stock = &tracker->stocks[tracker->num_tickers++];
  strcpy(stock->ticker, ticker);
  stock->price = price;
}

void update_stock(struct stock_tracker* tracker, const char* ticker, double price) {
  for (int i = 0; i < tracker->num_tickers; i++) {
    if (strcmp(tracker->stocks[i].ticker, ticker) == 0) {
      tracker->stocks[i].price = price;
      return;
    }
  }
  printf("Stock not found.\n");
}

int main() {
  struct stock_tracker tracker;
  tracker.num_tickers = 0;

  add_stock(&tracker, "AAPL", 123.45);
  add_stock(&tracker, "GOOG", 543.21);
  add_stock(&tracker, "FB", 21.34);

  print_stock_tracker(&tracker);

  update_stock(&tracker, "AAPL", 124.56);
  update_stock(&tracker, "FB", 22.34);

  print_stock_tracker(&tracker);

  return 0;
}