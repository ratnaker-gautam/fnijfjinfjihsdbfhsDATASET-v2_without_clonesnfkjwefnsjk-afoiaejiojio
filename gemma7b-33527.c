//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_Stocks 10
#define MAX_Transactions 100

typedef struct Stock {
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
} Stock;

typedef struct Transaction {
    char date[20];
    char time[20];
    char stockName[20];
    int quantity;
    double pricePerShare;
    double totalCost;
} Transaction;

Stock stocks[MAX_Stocks];
Transaction transactions[MAX_Transactions];

void calculateStockChange() {
    for (int i = 0; i < MAX_Stocks; i++) {
        stocks[i].change = (stocks[i].currentPrice - stocks[i].previousPrice) / stocks[i].previousPrice * 100;
    }
}

void calculateTransactionCost() {
    for (int i = 0; i < MAX_Transactions; i++) {
        transactions[i].totalCost = transactions[i].quantity * transactions[i].pricePerShare;
    }
}

void displayStockSummary() {
    printf("------------------------------------------------------------------------\n");
    printf("Stock Summary\n");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < MAX_Stocks; i++) {
        printf("Name: %s\n", stocks[i].name);
        printf("Current Price: %.2lf\n", stocks[i].currentPrice);
        printf("Previous Price: %.2lf\n", stocks[i].previousPrice);
        printf("Change: %.2lf%\n", stocks[i].change);
        printf("\n");
    }
}

void displayTransactionHistory() {
    printf("------------------------------------------------------------------------\n");
    printf("Transaction History\n");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < MAX_Transactions; i++) {
        printf("Date: %s\n", transactions[i].date);
        printf("Time: %s\n", transactions[i].time);
        printf("Stock Name: %s\n", transactions[i].stockName);
        printf("Quantity: %d\n", transactions[i].quantity);
        printf("Price Per Share: %.2lf\n", transactions[i].pricePerShare);
        printf("Total Cost: %.2lf\n", transactions[i].totalCost);
        printf("\n");
    }
}

int main() {
    // Initialize stocks and transactions
    for (int i = 0; i < MAX_Stocks; i++) {
        strcpy(stocks[i].name, "");
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].change = 0.0;
    }

    for (int i = 0; i < MAX_Transactions; i++) {
        strcpy(transactions[i].date, "");
        strcpy(transactions[i].time, "");
        strcpy(transactions[i].stockName, "");
        transactions[i].quantity = 0;
        transactions[i].pricePerShare = 0.0;
        transactions[i].totalCost = 0.0;
    }

    // Calculate stock change and transaction cost
    calculateStockChange();
    calculateTransactionCost();

    // Display stock summary and transaction history
    displayStockSummary();
    displayTransactionHistory();

    return 0;
}