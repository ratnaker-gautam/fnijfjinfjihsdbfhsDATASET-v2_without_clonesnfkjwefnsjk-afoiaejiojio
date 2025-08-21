//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
} stock_t;

int num_stocks = 0;
stock_t stocks[MAX_STOCKS];

void add_stock(char* name, char* symbol, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    stocks[num_stocks].name[0] = '\0';
    strncat(stocks[num_stocks].name, name, MAX_NAME_LEN - 1);

    stocks[num_stocks].symbol[0] = '\0';
    strncat(stocks[num_stocks].symbol, symbol, MAX_SYMBOL_LEN - 1);

    stocks[num_stocks].price = price;
    num_stocks++;
}

void print_stocks() {
    printf("Name\tSymbol\tPrice\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t%.2f\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }
}

int main() {
    add_stock("Apple Inc.", "AAPL", 150.00);
    add_stock("Microsoft Corporation", "MSFT", 200.00);
    add_stock("Amazon.com Inc.", "AMZN", 3000.00);

    print_stocks();

    return 0;
}