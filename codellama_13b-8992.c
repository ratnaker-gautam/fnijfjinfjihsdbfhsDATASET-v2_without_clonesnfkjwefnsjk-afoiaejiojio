//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <curl/curl.h>

#define MAX_SYMBOLS 100
#define MAX_NAME_LEN 20
#define MAX_PRICE_LEN 10

typedef struct {
  char symbol[MAX_NAME_LEN];
  char name[MAX_NAME_LEN];
  double price;
} Stock;

void init_stocks(Stock *stocks) {
  for (int i = 0; i < MAX_SYMBOLS; i++) {
    stocks[i].symbol[0] = '\0';
    stocks[i].name[0] = '\0';
    stocks[i].price = 0.0;
  }
}

void add_stock(Stock *stocks, const char *symbol, const char *name, double price) {
  for (int i = 0; i < MAX_SYMBOLS; i++) {
    if (stocks[i].symbol[0] == '\0') {
      strcpy(stocks[i].symbol, symbol);
      strcpy(stocks[i].name, name);
      stocks[i].price = price;
      break;
    }
  }
}

void remove_stock(Stock *stocks, const char *symbol) {
  for (int i = 0; i < MAX_SYMBOLS; i++) {
    if (strcmp(stocks[i].symbol, symbol) == 0) {
      stocks[i].symbol[0] = '\0';
      stocks[i].name[0] = '\0';
      stocks[i].price = 0.0;
      break;
    }
  }
}

void update_stock(Stock *stocks, const char *symbol, double price) {
  for (int i = 0; i < MAX_SYMBOLS; i++) {
    if (strcmp(stocks[i].symbol, symbol) == 0) {
      stocks[i].price = price;
      break;
    }
  }
}

void print_stocks(Stock *stocks) {
  printf("Stock Symbol\tName\tPrice\n");
  for (int i = 0; i < MAX_SYMBOLS; i++) {
    if (stocks[i].symbol[0] != '\0') {
      printf("%s\t%s\t%.2f\n", stocks[i].symbol, stocks[i].name, stocks[i].price);
    }
  }
}

int main() {
  Stock stocks[MAX_SYMBOLS];
  init_stocks(stocks);

  add_stock(stocks, "AAPL", "Apple Inc.", 123.45);
  add_stock(stocks, "GOOG", "Alphabet Inc.", 987.65);
  add_stock(stocks, "AMZN", "Amazon Inc.", 456.78);

  print_stocks(stocks);

  update_stock(stocks, "AAPL", 124.56);
  update_stock(stocks, "GOOG", 988.76);
  update_stock(stocks, "AMZN", 457.89);

  print_stocks(stocks);

  remove_stock(stocks, "AMZN");

  print_stocks(stocks);

  return 0;
}