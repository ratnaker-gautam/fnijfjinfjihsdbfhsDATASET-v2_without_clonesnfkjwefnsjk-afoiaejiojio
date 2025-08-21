//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_SYMBOLS 100
#define MAX_NAME_LENGTH 20
#define MAX_PRICE_LENGTH 10

typedef struct {
    char symbol[MAX_SYMBOLS];
    char name[MAX_NAME_LENGTH];
    char price[MAX_PRICE_LENGTH];
} stock;

stock stocks[MAX_SYMBOLS];
int num_stocks = 0;

void add_stock(char *symbol, char *name, char *price) {
    if (num_stocks >= MAX_SYMBOLS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strncpy(stocks[num_stocks].symbol, symbol, MAX_SYMBOLS);
    strncpy(stocks[num_stocks].name, name, MAX_NAME_LENGTH);
    strncpy(stocks[num_stocks].price, price, MAX_PRICE_LENGTH);

    num_stocks++;
}

void remove_stock(char *symbol) {
    int i;

    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i] = stocks[--num_stocks];
            break;
        }
    }
}

void display_stocks() {
    int i;

    for (i = 0; i < num_stocks; i++) {
        printf("%-20s %-20s %-10s\n", stocks[i].symbol, stocks[i].name, stocks[i].price);
    }
}

int main() {
    srand(time(NULL));

    add_stock("AAPL", "Apple Inc.", "123.45");
    add_stock("GOOG", "Alphabet Inc.", "789.00");
    add_stock("MSFT", "Microsoft Corporation", "345.67");

    display_stocks();

    remove_stock("AAPL");

    display_stocks();

    return 0;
}