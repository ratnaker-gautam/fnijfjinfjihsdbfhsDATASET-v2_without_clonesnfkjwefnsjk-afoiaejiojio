//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 100
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, double price, int quantity) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    stocks[num_stocks].quantity = quantity;

    num_stocks++;
}

void remove_stock(char* symbol) {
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

void print_stocks() {
    printf("Name\tSymbol\tPrice\tQuantity\n");

    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%-10s\t%-.2f\t%d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    srand(time(0));

    add_stock("Apple Inc.", "AAPL", 100.0, 1000);
    add_stock("Microsoft Corporation", "MSFT", 50.0, 500);
    add_stock("Amazon.com Inc.", "AMZN", 75.0, 750);

    print_stocks();

    remove_stock("AAPL");

    print_stocks();

    return 0;
}