//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SYMBOL_MAX_LEN 20
#define HIST_SIZE 100

typedef struct Stock {
  char symbol[SYMBOL_MAX_LEN];
  double currentPrice;
  double previousPrice;
  int historicalPrice[HIST_SIZE];
  int index;
} Stock;

Stock stocks[100];

void updateStock(char* symbol, double currentPrice, double previousPrice) {
  int i = 0;
  for (i = 0; i < 100; i++) {
    if (strcmp(stocks[i].symbol, symbol) == 0) {
      stocks[i].currentPrice = currentPrice;
      stocks[i].previousPrice = previousPrice;
      stocks[i].historicalPrice[stocks[i].index] = currentPrice;
      stocks[i].index++;
      break;
    }
  }

  if (i == 100) {
    printf("Error: Stock not found.\n");
  }
}

int main() {
  updateStock("AAPL", 150.0, 145.0);
  updateStock("TSLA", 90.0, 85.0);
  updateStock("amzn", 120.0, 115.0);

  printf("Stock information:\n");
  for (int i = 0; i < 100; i++) {
    if (stocks[i].symbol) {
      printf("%s: %.2lf, %.2lf, ", stocks[i].symbol, stocks[i].currentPrice, stocks[i].previousPrice);
      printf("Historical prices: ");
      for (int j = 0; j < stocks[i].index; j++) {
        printf("%lf ", stocks[i].historicalPrice[j]);
      }
      printf("\n");
    }
  }

  return 0;
}