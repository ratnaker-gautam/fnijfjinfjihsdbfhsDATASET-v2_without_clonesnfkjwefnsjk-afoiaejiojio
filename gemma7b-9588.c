//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_Stocks 10
#define MAX_Transactions 100

typedef struct Stock {
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
    double marketCap;
} Stock;

typedef struct Transaction {
    char date[20];
    char time[20];
    char stockName[20];
    int quantity;
    double pricePerShare;
    double totalCost;
} Transaction;

void calculateChange(Stock *stock) {
    double previousPrice = stock->previousPrice;
    double currentPrice = stock->currentPrice;
    stock->change = (currentPrice - previousPrice) / previousPrice * 100;
}

void calculateTotalCost(Transaction *transaction) {
    int quantity = transaction->quantity;
    double pricePerShare = transaction->pricePerShare;
    transaction->totalCost = quantity * pricePerShare;
}

int main() {
    // Create an array of stocks
    Stock stocks[MAX_Stocks] = {
        {"Apple", 150.0, 145.0, 0.0, 1000000},
        {"Microsoft", 200.0, 195.0, 0.0, 2000000},
        {"Amazon", 250.0, 240.0, 0.0, 3000000}
    };

    // Create an array of transactions
    Transaction transactions[MAX_Transactions] = {
        {"2023-01-01", "09:00:00", "Apple", 100, 155.0, 15500.0},
        {"2023-01-02", "10:00:00", "Microsoft", 50, 198.0, 10000.0},
        {"2023-01-03", "11:00:00", "Amazon", 20, 242.0, 4840.0}
    };

    // Calculate the change for each stock
    for (int i = 0; i < MAX_Stocks; i++) {
        calculateChange(&stocks[i]);
    }

    // Calculate the total cost for each transaction
    for (int i = 0; i < MAX_Transactions; i++) {
        calculateTotalCost(&transactions[i]);
    }

    // Print the results
    for (int i = 0; i < MAX_Stocks; i++) {
        printf("Stock: %s, Change: %.2f%%, Market Cap: %.0f\n", stocks[i].name, stocks[i].change, stocks[i].marketCap);
    }

    for (int i = 0; i < MAX_Transactions; i++) {
        printf("Transaction: %s %s, Stock: %s, Quantity: %d, Price Per Share: %.2f, Total Cost: %.2f\n", transactions[i].date, transactions[i].time, transactions[i].stockName, transactions[i].quantity, transactions[i].pricePerShare, transactions[i].totalCost);
    }

    return 0;
}