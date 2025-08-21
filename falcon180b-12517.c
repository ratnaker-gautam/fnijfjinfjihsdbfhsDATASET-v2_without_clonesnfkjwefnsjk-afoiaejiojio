//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 50
#define MAX_NAME_LENGTH 20
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[10];
    float price;
} Stock;

void addStock(Stock* stocks, int numStocks, char* name, char* symbol, float price) {
    if (numStocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    int i;
    for (i = 0; i < numStocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            printf("Error: Duplicate stock symbol.\n");
            return;
        }
    }

    strcpy(stocks[numStocks].name, name);
    strcpy(stocks[numStocks].symbol, symbol);
    stocks[numStocks].price = price;
    numStocks++;
}

void printStocks(Stock* stocks, int numStocks) {
    printf("Name\tSymbol\tPrice\n");
    for (int i = 0; i < numStocks; i++) {
        printf("%-20s\t%s\t%.2f\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }
}

void sortStocks(Stock* stocks, int numStocks, int (*compare)(const void*, const void*)) {
    qsort(stocks, numStocks, sizeof(Stock), compare);
}

int comparePrices(const void* a, const void* b) {
    const Stock* stockA = (const Stock*)a;
    const Stock* stockB = (const Stock*)b;

    if (stockA->price > stockB->price) {
        return 1;
    } else if (stockA->price < stockB->price) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    addStock(stocks, numStocks, "Apple", "AAPL", 150.00);
    addStock(stocks, numStocks, "Google", "GOOG", 1000.00);
    addStock(stocks, numStocks, "Microsoft", "MSFT", 200.00);

    printStocks(stocks, numStocks);

    sortStocks(stocks, numStocks, comparePrices);

    printf("Sorted by price:\n");
    printStocks(stocks, numStocks);

    return 0;
}