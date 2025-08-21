//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_SHARES 1000000

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int shares;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks;

void add_stock(char *name, char *symbol, double price, int shares) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Cannot add more stocks.\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
    strncpy(stocks[num_stocks].symbol, symbol, MAX_SYMBOL_LEN);
    stocks[num_stocks].price = price;
    stocks[num_stocks].shares = shares;

    num_stocks++;
}

void remove_stock(int index) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    num_stocks--;
    for (int i = index; i < num_stocks; i++) {
        stocks[i] = stocks[i+1];
    }
}

void update_stock(int index, double price, int shares) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    stocks[index].price = price;
    stocks[index].shares = shares;
}

void print_stocks() {
    printf("Name\tSymbol\tPrice\tShares\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t%.2f\t%d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].shares);
    }
}

int main() {
    add_stock("Google", "GOOG", 1000.00, 10000);
    add_stock("Amazon", "AMZN", 2000.00, 5000);
    add_stock("Apple", "AAPL", 3000.00, 2000);

    print_stocks();

    remove_stock(1);

    print_stocks();

    update_stock(0, 4000.00, 8000);

    print_stocks();

    return 0;
}