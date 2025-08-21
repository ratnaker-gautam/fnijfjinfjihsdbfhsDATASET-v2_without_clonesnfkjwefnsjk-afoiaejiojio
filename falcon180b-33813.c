//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50
#define MAX_SYMBOL_LENGTH 10
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double price;
} stock_t;

stock_t stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Sorry, you can't add any more stocks!\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LENGTH);
    strncpy(stocks[num_stocks].symbol, symbol, MAX_SYMBOL_LENGTH);
    stocks[num_stocks].price = price;

    num_stocks++;
}

void print_stocks() {
    printf("Name\tSymbol\tPrice\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%-10s\t%10.2f\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }
}

int main() {
    srand(time(NULL));

    add_stock("Apple", "AAPL", 133.45);
    add_stock("Google", "GOOGL", 1023.19);
    add_stock("Microsoft", "MSFT", 86.07);
    add_stock("Amazon", "AMZN", 1754.61);

    print_stocks();

    return 0;
}