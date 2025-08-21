//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_PRICE 1000
#define MIN_PRICE 1
#define MAX_CHANGE 100
#define MIN_CHANGE -100

struct stock {
  char name[100];
  int price;
  int change;
};

struct stock stocks[MAX_STOCKS];

void init_stocks() {
  for (int i = 0; i < MAX_STOCKS; i++) {
    sprintf(stocks[i].name, "Stock %d", i);
    stocks[i].price = rand() % (MAX_PRICE - MIN_PRICE + 1) + MIN_PRICE;
    stocks[i].change = rand() % (MAX_CHANGE - MIN_CHANGE + 1) + MIN_CHANGE;
  }
}

void update_stocks() {
  for (int i = 0; i < MAX_STOCKS; i++) {
    stocks[i].price += stocks[i].change;
    if (stocks[i].price < MIN_PRICE) {
      stocks[i].price = MIN_PRICE;
    } else if (stocks[i].price > MAX_PRICE) {
      stocks[i].price = MAX_PRICE;
    }
  }
}

void display_stocks() {
  for (int i = 0; i < MAX_STOCKS; i++) {
    printf("%s: %d (%+d)\n", stocks[i].name, stocks[i].price, stocks[i].change);
  }
}

int main() {
  srand(time(NULL));

  init_stocks();
  update_stocks();
  display_stocks();

  return 0;
}