//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int num_shares;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, double price, int num_shares) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
    strncpy(stocks[num_stocks].symbol, symbol, MAX_SYMBOL_LEN);
    stocks[num_stocks].price = price;
    stocks[num_stocks].num_shares = num_shares;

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

void update_stock(char* symbol, double price, int num_shares) {
    int i;

    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            stocks[i].num_shares = num_shares;
            break;
        }
    }
}

void print_stocks() {
    int i;

    for (i = 0; i < num_stocks; i++) {
        printf("%-20s %-10s $%.2f %d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].num_shares);
    }
}

int main() {
    add_stock("Apple Inc.", "AAPL", 150.00, 100);
    add_stock("Microsoft Corporation", "MSFT", 250.00, 50);
    add_stock("Amazon.com Inc.", "AMZN", 3000.00, 10);

    print_stocks();

    remove_stock("AAPL");

    print_stocks();

    update_stock("MSFT", 275.00, 75);

    print_stocks();

    return 0;
}