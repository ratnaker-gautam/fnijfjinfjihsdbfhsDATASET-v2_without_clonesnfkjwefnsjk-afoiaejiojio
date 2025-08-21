//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_Stocks 10
#define MAX_Transactions 100

typedef struct Stock {
  char name[20];
  double currentPrice;
  double previousPrice;
  int quantity;
  time_t timestamp;
} Stock;

typedef struct Transaction {
  Stock stock;
  double quantity;
  double pricePerShare;
  time_t timestamp;
} Transaction;

Stock stocks[MAX_Stocks];
Transaction transactions[MAX_Transactions];

void updateStock(Stock *stock, double newPrice) {
  stock->previousPrice = stock->currentPrice;
  stock->currentPrice = newPrice;
  stock->timestamp = time(NULL);
}

void recordTransaction(Stock *stock, double quantity, double pricePerShare) {
  transactions[MAX_Transactions - 1] = (Transaction){
    .stock = stock,
    .quantity = quantity,
    .pricePerShare = pricePerShare,
    .timestamp = time(NULL)
  };
}

int main() {
  int i, j;

  // Initialize stocks
  for (i = 0; i < MAX_Stocks; i++) {
    stocks[i].name[0] = '\0';
    stocks[i].currentPrice = 0.0;
    stocks[i].previousPrice = 0.0;
    stocks[i].quantity = 0;
    stocks[i].timestamp = 0;
  }

  // Record a few transactions
  recordTransaction(&stocks[0], 10, 100.0);
  recordTransaction(&stocks[0], 20, 102.0);
  recordTransaction(&stocks[1], 15, 105.0);

  // Print stock information
  for (i = 0; i < MAX_Stocks; i++) {
    printf("Stock: %s\n", stocks[i].name);
    printf("Current Price: %.2f\n", stocks[i].currentPrice);
    printf("Previous Price: %.2f\n", stocks[i].previousPrice);
    printf("Quantity: %d\n", stocks[i].quantity);
    printf("Timestamp: %ld\n", stocks[i].timestamp);
    printf("\n");
  }

  // Print transaction information
  for (i = 0; i < MAX_Transactions; i++) {
    printf("Transaction: %d\n", i);
    printf("Stock: %s\n", transactions[i].stock.name);
    printf("Quantity: %d\n", transactions[i].quantity);
    printf("Price per Share: %.2f\n", transactions[i].pricePerShare);
    printf("Timestamp: %ld\n", transactions[i].timestamp);
    printf("\n");
  }

  return 0;
}