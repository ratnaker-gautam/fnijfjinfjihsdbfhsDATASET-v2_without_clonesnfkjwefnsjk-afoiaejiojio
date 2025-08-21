//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_Stocks 10
#define MAX_Transactions 100

typedef struct Stock {
    char name[20];
    double currentPrice;
    double previousPrice;
    int quantity;
} Stock;

typedef struct Transaction {
    char date[20];
    char time[20];
    char stockName[20];
    double quantity;
    double pricePerShare;
} Transaction;

Stock stocks[MAX_Stocks];
Transaction transactions[MAX_Transactions];

void initializeStocks() {
    for (int i = 0; i < MAX_Stocks; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].quantity = 0;
    }
}

void initializeTransactions() {
    for (int i = 0; i < MAX_Transactions; i++) {
        transactions[i].date[0] = '\0';
        transactions[i].time[0] = '\0';
        transactions[i].stockName[0] = '\0';
        transactions[i].quantity = 0;
        transactions[i].pricePerShare = 0.0;
    }
}

void addStock(char *name, double currentPrice, double previousPrice, int quantity) {
    for (int i = 0; i < MAX_Stocks; i++) {
        if (stocks[i].name[0] == '\0') {
            strcpy(stocks[i].name, name);
            stocks[i].currentPrice = currentPrice;
            stocks[i].previousPrice = previousPrice;
            stocks[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Stock list is full.\n");
}

void addTransaction(char *date, char *time, char *stockName, int quantity, double pricePerShare) {
    for (int i = 0; i < MAX_Transactions; i++) {
        if (transactions[i].date[0] == '\0') {
            strcpy(transactions[i].date, date);
            strcpy(transactions[i].time, time);
            strcpy(transactions[i].stockName, stockName);
            transactions[i].quantity = quantity;
            transactions[i].pricePerShare = pricePerShare;
            return;
        }
    }

    printf("Error: Transaction list is full.\n");
}

void printStocks() {
    for (int i = 0; i < MAX_Stocks; i++) {
        if (stocks[i].name[0] != '\0') {
            printf("Name: %s, Current Price: %.2lf, Previous Price: %.2lf, Quantity: %d\n", stocks[i].name, stocks[i].currentPrice, stocks[i].previousPrice, stocks[i].quantity);
        }
    }
}

void printTransactions() {
    for (int i = 0; i < MAX_Transactions; i++) {
        if (transactions[i].date[0] != '\0') {
            printf("Date: %s, Time: %s, Stock Name: %s, Quantity: %d, Price Per Share: %.2lf\n", transactions[i].date, transactions[i].time, transactions[i].stockName, transactions[i].quantity, transactions[i].pricePerShare);
        }
    }
}

int main() {
    initializeStocks();
    initializeTransactions();

    addStock("ABC", 100.0, 90.0, 100);
    addStock("XYZ", 200.0, 190.0, 50);
    addTransaction("2023-01-01", "10:00:00", "ABC", 20, 105.0);
    addTransaction("2023-01-02", "12:00:00", "XYZ", 30, 202.0);

    printStocks();
    printTransactions();

    return 0;
}