//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SYMBOL_MAX 10
#define HIST_SIZE 100

struct Stock {
  char symbol[SYMBOL_MAX];
  double currentPrice;
  double previousPrice;
  double change;
  double movingAverage;
  int histogram[HIST_SIZE];
};

int main() {

  struct Stock stocks[10];
  int i;

  // Initialize stocks
  for (i = 0; i < 10; i++) {
    stocks[i].symbol[0] = 'a' + i;
    stocks[i].currentPrice = 100 + i;
    stocks[i].previousPrice = 100 + i - 1;
    stocks[i].change = (stocks[i].currentPrice - stocks[i].previousPrice) / stocks[i].previousPrice * 100;
    stocks[i].movingAverage = 0.5 * (stocks[i].currentPrice + stocks[i].previousPrice);
    for (int j = 0; j < HIST_SIZE; j++) {
      stocks[i].histogram[j] = 0;
    }
  }

  // Calculate histogram
  for (i = 0; i < 10; i++) {
    int price = (int)(stocks[i].currentPrice);
    stocks[i].histogram[price]++;
  }

  // Print results
  for (i = 0; i < 10; i++) {
    printf("Symbol: %s, Current Price: %.2f, Previous Price: %.2f, Change: %.2f%%, Moving Average: %.2f\n", stocks[i].symbol, stocks[i].currentPrice, stocks[i].previousPrice, stocks[i].change, stocks[i].movingAverage);
    printf("Histogram:\n");
    for (int j = 0; j < HIST_SIZE; j++) {
      printf("%d: %d\n", j, stocks[i].histogram[j]);
    }
    printf("\n");
  }

  return 0;
}