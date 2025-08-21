//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 50
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    float price;
    int quantity;
} Stock;

void init_stock(Stock* stock) {
    strcpy(stock->name, "Unknown");
    strcpy(stock->symbol, "UNK");
    stock->price = 0.0;
    stock->quantity = 0;
}

void print_stock(Stock* stock) {
    printf("Name: %s\n", stock->name);
    printf("Symbol: %s\n", stock->symbol);
    printf("Price: $%.2f\n", stock->price);
    printf("Quantity: %d\n", stock->quantity);
}

int compare_stocks(const void* a, const void* b) {
    const Stock* stockA = (const Stock*)a;
    const Stock* stockB = (const Stock*)b;

    if (stockA->price > stockB->price) {
        return -1;
    } else if (stockA->price < stockB->price) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    init_stock(&stocks[numStocks]);
    strcpy(stocks[numStocks].symbol, "AAPL");
    stocks[numStocks].price = 150.0;
    stocks[numStocks].quantity = 10;
    numStocks++;

    init_stock(&stocks[numStocks]);
    strcpy(stocks[numStocks].symbol, "GOOG");
    stocks[numStocks].price = 1200.0;
    stocks[numStocks].quantity = 5;
    numStocks++;

    init_stock(&stocks[numStocks]);
    strcpy(stocks[numStocks].symbol, "MSFT");
    stocks[numStocks].price = 300.0;
    stocks[numStocks].quantity = 20;
    numStocks++;

    qsort(stocks, numStocks, sizeof(Stock), compare_stocks);

    printf("Sorted by price (highest to lowest):\n");
    for (int i = 0; i < numStocks; i++) {
        print_stock(&stocks[i]);
    }

    return 0;
}