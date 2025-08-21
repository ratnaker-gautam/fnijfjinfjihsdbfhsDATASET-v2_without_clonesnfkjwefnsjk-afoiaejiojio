//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50
#define MAX_SYMBOL_LENGTH 10
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    char price[MAX_PRICE_LENGTH];
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(Stock* new_stock) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, new_stock->name);
    strcpy(stocks[num_stocks].symbol, new_stock->symbol);
    strcpy(stocks[num_stocks].price, new_stock->price);

    num_stocks++;
}

void print_stocks() {
    printf("Name\tSymbol\tPrice\n");

    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t%s\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }
}

int main() {
    srand(time(NULL));

    add_stock(&(Stock){.name = "Apple",.symbol = "AAPL",.price = "125.00" });
    add_stock(&(Stock){.name = "Google",.symbol = "GOOG",.price = "750.00" });
    add_stock(&(Stock){.name = "Amazon",.symbol = "AMZN",.price = "1500.00" });

    print_stocks();

    return 0;
}