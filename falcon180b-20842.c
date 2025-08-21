//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: shocked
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
} Stock;

int num_stocks = 0;
Stock stocks[MAX_STOCKS];

void add_stock(char *name, char *symbol, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;

    num_stocks++;
}

void remove_stock(char *symbol) {
    int i;

    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            num_stocks--;

            for (int j = i; j < num_stocks; j++) {
                stocks[j] = stocks[j + 1];
            }

            break;
        }
    }
}

void update_price(char *symbol, double price) {
    int i;

    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            break;
        }
    }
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

    update_price("AAPL", 160.00);

    print_stocks();

    remove_stock("MSFT");

    print_stocks();

    return 0;
}