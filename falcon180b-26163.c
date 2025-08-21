//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    time_t last_updated;
} stock_t;

int num_stocks = 0;
stock_t stocks[MAX_STOCKS];

void add_stock(char* name, char* symbol, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
    strncpy(stocks[num_stocks].symbol, symbol, MAX_SYMBOL_LEN);
    stocks[num_stocks].price = price;
    stocks[num_stocks].last_updated = time(NULL);

    num_stocks++;
}

void update_stock(char* symbol, double price) {
    int i;

    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            stocks[i].last_updated = time(NULL);

            printf("Stock %s updated to $%.2f at %s.\n", stocks[i].name, price, ctime(&stocks[i].last_updated));

            return;
        }
    }

    printf("Stock not found.\n");
}

void print_stocks() {
    int i;
    time_t current_time = time(NULL);

    printf("Name\tSymbol\tPrice\tLast Updated\n");

    for (i = 0; i < num_stocks; i++) {
        if (difftime(current_time, stocks[i].last_updated) > 60) {
            printf("%-20s %-10s $%.2f %s\n", stocks[i].name, stocks[i].symbol, stocks[i].price, ctime(&stocks[i].last_updated));
        } else {
            printf("%-20s %-10s $%.2f %s (updated recently)\n", stocks[i].name, stocks[i].symbol, stocks[i].price, ctime(&stocks[i].last_updated));
        }
    }
}

int main() {
    add_stock("Apple Inc.", "AAPL", 150.00);
    add_stock("Microsoft Corporation", "MSFT", 200.00);
    add_stock("Amazon.com Inc.", "AMZN", 3000.00);

    print_stocks();

    update_stock("AAPL", 160.00);
    update_stock("AMZN", 3100.00);

    print_stocks();

    return 0;
}