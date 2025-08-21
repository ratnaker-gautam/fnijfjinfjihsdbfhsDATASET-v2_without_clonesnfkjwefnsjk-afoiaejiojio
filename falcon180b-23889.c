//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    char price[MAX_PRICE_LEN];
} stock_t;

stock_t stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, char* price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    strcpy(stocks[num_stocks].price, price);

    num_stocks++;
}

void remove_stock(int index) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    num_stocks--;

    for (int i = index; i < num_stocks; i++) {
        strcpy(stocks[i].name, stocks[i+1].name);
        strcpy(stocks[i].symbol, stocks[i+1].symbol);
        strcpy(stocks[i].price, stocks[i+1].price);
    }
}

void display_stocks() {
    printf("Name\tSymbol\tPrice\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t%s\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }
}

int main() {
    add_stock("Apple", "AAPL", "150.00");
    add_stock("Google", "GOOG", "1000.00");
    add_stock("Microsoft", "MSFT", "200.00");

    display_stocks();

    remove_stock(1);

    display_stocks();

    return 0;
}