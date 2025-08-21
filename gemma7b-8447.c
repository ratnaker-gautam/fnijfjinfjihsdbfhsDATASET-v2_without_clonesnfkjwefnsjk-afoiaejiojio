//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_STOCK_NUM 10

typedef struct Stock {
  char name[20];
  double currentPrice;
  double previousPrice;
  double change;
  double changePercent;
} Stock;

Stock stocks[MAX_STOCK_NUM] = {
  {"Apple Inc.", 140.25, 138.25, 2.00, 1.48},
  {"Microsoft Corp.", 250.00, 248.00, 2.00, 0.81},
  {"Amazon Inc.", 120.00, 118.00, 2.00, 1.69},
  {"Tesla Inc.", 800.00, 780.00, 20.00, 2.56},
  {"Google Inc.", 180.00, 178.00, 2.00, 1.10},
  {"Intel Corp.", 110.00, 108.00, 2.00, 1.85},
  {"Oracle Corp.", 125.00, 122.00, 3.00, 2.48},
  {"IBM Corp.", 145.00, 142.00, 3.00, 2.03},
  {"Boeing Co.", 400.00, 398.00, 2.00, 0.51},
  {"Ford Motor Co.", 185.00, 182.00, 3.00, 1.61}
};

void updateStockPrices() {
  for (int i = 0; i < MAX_STOCK_NUM; i++) {
    stocks[i].currentPrice = rand() % 10 + 100;
    stocks[i].previousPrice = rand() % 10 + 100;
    stocks[i].change = stocks[i].currentPrice - stocks[i].previousPrice;
    stocks[i].changePercent = (stocks[i].change / stocks[i].previousPrice) * 100;
  }
}

int main() {
  updateStockPrices();

  printf("Stock Market Tracker\n");
  printf("------------------------\n");

  for (int i = 0; i < MAX_STOCK_NUM; i++) {
    printf("%s: $%.2lf, Change: $%.2lf, Change Percent: %.2lf%%\n", stocks[i].name, stocks[i].currentPrice, stocks[i].change, stocks[i].changePercent);
  }

  sleep(1);
  system("clear");

  return 0;
}