//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50
#define MAX_SYMBOL_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    float price;
    float change;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void print_stock(Stock *stock) {
    printf("Name: %s\n", stock->name);
    printf("Symbol: %s\n", stock->symbol);
    printf("Price: %.2f\n", stock->price);
    printf("Change: %.2f%%\n\n", stock->change);
}

void print_all_stocks() {
    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }
}

int main() {
    // Initialize the stock data.
    strcpy(stocks[0].name, "Apple Inc.");
    strcpy(stocks[0].symbol, "AAPL");
    stocks[0].price = 142.99;
    stocks[0].change = 1.23;

    strcpy(stocks[1].name, "Microsoft Corporation");
    strcpy(stocks[1].symbol, "MSFT");
    stocks[1].price = 339.46;
    stocks[1].change = -0.98;

    strcpy(stocks[2].name, "Alphabet Inc.");
    strcpy(stocks[2].symbol, "GOOG");
    stocks[2].price = 2734.56;
    stocks[2].change = 2.15;

    // Print the stock data.
    print_all_stocks();

    return 0;
}