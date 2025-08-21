//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_STOCK_NAME_LEN 50
#define MAX_STOCK_SYMBOL_LEN 10

typedef struct {
    char name[MAX_STOCK_NAME_LEN];
    char symbol[MAX_STOCK_SYMBOL_LEN];
    double price;
    time_t timestamp;
} stock_t;

stock_t stocks[MAX_STOCKS] = {0};
int num_stocks = 0;

void add_stock(char* name, char* symbol, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Maximum number of stocks reached.\n");
        return;
    }

    int i;
    for (i = 0; i < num_stocks; i++) {
        if (!strcmp(stocks[i].symbol, symbol)) {
            printf("Stock with symbol %s already exists.\n", symbol);
            return;
        }
    }

    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    stocks[num_stocks].timestamp = time(NULL);

    num_stocks++;
}

void update_stock_price(char* symbol, double price) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (!strcmp(stocks[i].symbol, symbol)) {
            stocks[i].price = price;
            stocks[i].timestamp = time(NULL);
            printf("Stock price for %s updated to $%.2f.\n", stocks[i].symbol, price);
            return;
        }
    }

    printf("Stock with symbol %s not found.\n", symbol);
}

void display_stocks() {
    if (num_stocks == 0) {
        printf("No stocks added.\n");
        return;
    }

    printf("Name\tSymbol\tPrice\tTimestamp\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t$%.2f\t%s\n", stocks[i].name, stocks[i].symbol, stocks[i].price, ctime(&stocks[i].timestamp));
    }
}

int main() {
    add_stock("Apple Inc.", "AAPL", 145.09);
    add_stock("Microsoft Corporation", "MSFT", 259.97);
    add_stock("Amazon.com Inc.", "AMZN", 3456.77);

    display_stocks();

    update_stock_price("AAPL", 146.12);

    display_stocks();

    return 0;
}