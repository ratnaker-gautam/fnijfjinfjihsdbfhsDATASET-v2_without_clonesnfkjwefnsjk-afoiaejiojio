//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50
#define MAX_SYMBOL_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double current_price;
    int num_shares;
} Stock;

void initialize_stock(Stock* s, char* name, char* symbol, double price, int num_shares) {
    strncpy(s->name, name, MAX_NAME_LENGTH);
    strncpy(s->symbol, symbol, MAX_SYMBOL_LENGTH);
    s->current_price = price;
    s->num_shares = num_shares;
}

void print_stock(Stock s) {
    printf("Name: %s\n", s.name);
    printf("Symbol: %s\n", s.symbol);
    printf("Current Price: $%.2f\n", s.current_price);
    printf("Number of Shares: %d\n\n", s.num_shares);
}

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    initialize_stock(&stocks[num_stocks], "Apple", "AAPL", 145.52, 100);
    num_stocks++;

    initialize_stock(&stocks[num_stocks], "Microsoft", "MSFT", 259.97, 50);
    num_stocks++;

    initialize_stock(&stocks[num_stocks], "Amazon", "AMZN", 3456.78, 25);
    num_stocks++;

    while (1) {
        printf("Stock Market Tracker\n");
        printf("=====================\n");

        for (int i = 0; i < num_stocks; i++) {
            print_stock(stocks[i]);
        }

        printf("Press any key to continue...\n");
        getchar();
    }

    return 0;
}