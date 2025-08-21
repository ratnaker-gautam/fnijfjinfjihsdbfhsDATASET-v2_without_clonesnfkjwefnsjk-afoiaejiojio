//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SYMBOLS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    char symbol[10];
    double price;
} Stock;

typedef struct {
    char symbol[10];
    char type;
    double quantity;
    double price;
} Transaction;

Stock stocks[MAX_SYMBOLS];
Transaction transactions[MAX_TRANSACTIONS];
int numStocks = 0;
int numTransactions = 0;

void addStock(char *symbol, double price) {
    if (numStocks >= MAX_SYMBOLS) {
        printf("Error: maximum number of stocks reached.\n");
        return;
    }
    strcpy(stocks[numStocks].symbol, symbol);
    stocks[numStocks].price = price;
    numStocks++;
}

int findStock(char *symbol) {
    int i;
    for (i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            return i;
        }
    }
    return -1;
}

void addTransaction(char *symbol, char type, double quantity, double price) {
    if (numTransactions >= MAX_TRANSACTIONS) {
        printf("Error: maximum number of transactions reached.\n");
        return;
    }
    int stockIndex = findStock(symbol);
    if (stockIndex == -1) {
        printf("Error: stock not found.\n");
        return;
    }
    strcpy(transactions[numTransactions].symbol, symbol);
    transactions[numTransactions].type = type;
    transactions[numTransactions].quantity = quantity;
    transactions[numTransactions].price = price;
    numTransactions++;
}

void printStockInfo(int stockIndex) {
    printf("Stock: %s\n", stocks[stockIndex].symbol);
    printf("Price: $%.2f\n", stocks[stockIndex].price);
}

void printTransactionInfo(int transactionIndex) {
    printf("Transaction:\n");
    printf("Symbol: %s\n", transactions[transactionIndex].symbol);
    printf("Type: %c\n", transactions[transactionIndex].type);
    printf("Quantity: %d\n", (int)transactions[transactionIndex].quantity);
    printf("Price: $%.2f\n", transactions[transactionIndex].price);
}

int main() {
    addStock("AAPL", 150.00);
    addStock("GOOG", 1000.00);
    addTransaction("AAPL", 'B', 10, 145.50);
    addTransaction("GOOG", 'S', 5, 980.00);
    printStockInfo(0);
    printTransactionInfo(0);
    return 0;
}