//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_Stocks 10
#define MAX_Transactions 100

struct Stock {
  char name[20];
  double currentPrice;
  double previousPrice;
  int quantity;
  double totalValue;
};

struct Transaction {
  char date[20];
  char time[20];
  char stockName[20];
  double quantity;
  double pricePerShare;
  double totalCost;
  double profitLoss;
};

void calculateStockValues(struct Stock *stocks) {
  for (int i = 0; i < MAX_Stocks; i++) {
    stocks[i].totalValue = stocks[i].quantity * stocks[i].currentPrice;
  }
}

void calculateTransactionCosts(struct Transaction *transactions) {
  for (int i = 0; i < MAX_Transactions; i++) {
    transactions[i].totalCost = transactions[i].quantity * transactions[i].pricePerShare;
    transactions[i].profitLoss = transactions[i].totalCost - transactions[i].totalCost;
  }
}

int main() {
  struct Stock stocks[MAX_Stocks] = {
    {"Apple", 100.0, 90.0, 100, 10000.0},
    {"Microsoft", 200.0, 190.0, 50, 10000.0},
    {"Amazon", 300.0, 290.0, 75, 10000.0}
  };

  struct Transaction transactions[MAX_Transactions] = {
    {"01/01/2023", "09:00", "Apple", 50, 105.0, 5250.0, 5250.0},
    {"01/02/2023", "10:00", "Microsoft", 25, 195.0, 4875.0, 4875.0}
  };

  calculateStockValues(stocks);
  calculateTransactionCosts(transactions);

  for (int i = 0; i < MAX_Stocks; i++) {
    printf("Stock: %s, Current Price: %.2lf, Total Value: %.2lf\n", stocks[i].name, stocks[i].currentPrice, stocks[i].totalValue);
  }

  for (int i = 0; i < MAX_Transactions; i++) {
    printf("Transaction: %s, %s, Stock: %s, Quantity: %d, Price Per Share: %.2lf, Total Cost: %.2lf, Profit/Loss: %.2lf\n", transactions[i].date, transactions[i].time, transactions[i].stockName, transactions[i].quantity, transactions[i].pricePerShare, transactions[i].totalCost, transactions[i].profitLoss);
  }

  return 0;
}