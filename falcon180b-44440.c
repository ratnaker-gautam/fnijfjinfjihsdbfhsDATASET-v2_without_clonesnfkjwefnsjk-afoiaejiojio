//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_DECIMALS 3

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    double change;
    double change_percent;
} stock_t;

int main() {
    srand(time(NULL));

    stock_t stocks[MAX_STOCKS];
    int num_stocks = 0;

    // Initialize stocks
    stocks[num_stocks++] = (stock_t) {
       .name = "Apple",
       .symbol = "AAPL",
       .price = 150.0,
       .change = 0.0,
       .change_percent = 0.0
    };

    stocks[num_stocks++] = (stock_t) {
       .name = "Amazon",
       .symbol = "AMZN",
       .price = 3000.0,
       .change = 0.0,
       .change_percent = 0.0
    };

    stocks[num_stocks++] = (stock_t) {
       .name = "Google",
       .symbol = "GOOG",
       .price = 2000.0,
       .change = 0.0,
       .change_percent = 0.0
    };

    // Simulate stock market changes
    for (int i = 0; i < num_stocks; i++) {
        stocks[i].change = rand() % 50 - 25;
        stocks[i].change_percent = (stocks[i].change / stocks[i].price) * 100;
    }

    // Print stock market changes
    printf("Stock Market Tracker\n\n");
    printf("Name\tSymbol\tPrice\tChange\tChange %\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%-10s\t$%.2f\t$%.2f\t%.2f %%\n",
                stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].change, stocks[i].change_percent);
    }

    return 0;
}