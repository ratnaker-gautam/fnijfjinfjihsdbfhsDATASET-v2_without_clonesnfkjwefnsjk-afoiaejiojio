//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STOCKS 10
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    float price;
    int quantity;
} Stock;

void add_stock(Stock* stocks, int num_stocks, char* name, char* symbol, float price, int quantity) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    stocks[num_stocks].quantity = quantity;

    num_stocks++;
}

void display_stocks(Stock* stocks, int num_stocks) {
    printf("Stock Name\tStock Symbol\tPrice\tQuantity\n");

    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t%.2f\t%d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    add_stock(stocks, num_stocks, "Apple Inc.", "AAPL", 150.50, 100);
    add_stock(stocks, num_stocks, "Microsoft Corporation", "MSFT", 246.50, 200);
    add_stock(stocks, num_stocks, "Amazon.com Inc.", "AMZN", 3456.78, 50);

    display_stocks(stocks, num_stocks);

    return 0;
}