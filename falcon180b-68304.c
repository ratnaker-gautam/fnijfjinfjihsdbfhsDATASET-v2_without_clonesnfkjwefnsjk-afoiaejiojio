//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_SYMBOLS 10

typedef struct {
    char symbol[MAX_SYMBOLS];
    double price;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks;

void add_stock(char* symbol, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strncpy(stocks[num_stocks].symbol, symbol, MAX_SYMBOLS);
    stocks[num_stocks].price = price;
    num_stocks++;
}

void remove_stock(char* symbol) {
    int i;

    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            memmove(&stocks[i], &stocks[i+1], sizeof(Stock) * (num_stocks - i - 1));
            num_stocks--;
            break;
        }
    }
}

void update_stock(char* symbol, double price) {
    int i;

    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            break;
        }
    }
}

void print_stocks() {
    int i;

    for (i = 0; i < num_stocks; i++) {
        printf("%-10s $%.2f\n", stocks[i].symbol, stocks[i].price);
    }
}

int main() {
    add_stock("AAPL", 200.00);
    add_stock("GOOG", 1000.00);
    add_stock("MSFT", 150.00);

    print_stocks();

    remove_stock("GOOG");

    print_stocks();

    update_stock("AAPL", 210.00);

    print_stocks();

    return 0;
}