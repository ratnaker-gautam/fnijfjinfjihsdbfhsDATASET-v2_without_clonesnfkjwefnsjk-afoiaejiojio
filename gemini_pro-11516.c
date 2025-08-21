//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A struct to store information about a stock
typedef struct {
  char symbol[8];
  double price;
  double change;
  double volume;
} Stock;

// A function to print information about a stock
void printStock(Stock stock) {
  printf("%s: $%.2f (%.2f%%)\n", stock.symbol, stock.price, stock.change);
}

// A function to get the current price of a stock from Yahoo Finance
double getStockPrice(char symbol[]) {
  char url[100];
  sprintf(url, "http://finance.yahoo.com/quote/%s?p=%s&.tsrc=fin-srch", symbol, symbol);

  FILE *fp = fopen(url, "r");
  if (fp == NULL) {
    return -1;
  }

  char line[1024];
  while (fgets(line, 1024, fp) != NULL) {
    if (strstr(line, "\"regularMarketPrice\":") != NULL) {
      char *start = strstr(line, "\"regularMarketPrice\":");
      char *end = strstr(start, "}");
      char price[10];
      strncpy(price, start + 22, end - start - 22);
      return atof(price);
    }
  }

  fclose(fp);
  return -1;
}

// A function to track the stock market
void trackStockMarket() {
  // Get the list of stocks to track
  FILE *fp = fopen("stocks.txt", "r");
  if (fp == NULL) {
    printf("Error opening file stocks.txt\n");
    return;
  }

  char line[1024];
  int numStocks = 0;
  while (fgets(line, 1024, fp) != NULL) {
    numStocks++;
  }
  fclose(fp);

  Stock stocks[numStocks];

  // Get the current price of each stock
  fp = fopen("stocks.txt", "r");
  int i = 0;
  while (fgets(line, 1024, fp) != NULL) {
    char symbol[8];
    sscanf(line, "%s", symbol);
    stocks[i].price = getStockPrice(symbol);
    i++;
  }
  fclose(fp);

  // Print the current price of each stock
  for (i = 0; i < numStocks; i++) {
    printStock(stocks[i]);
  }
}

// The main function
int main() {
  // Track the stock market
  trackStockMarket();

  return 0;
}