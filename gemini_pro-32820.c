//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_STOCK_NAME_LEN 32

typedef struct {
    char name[MAX_STOCK_NAME_LEN];
    double price;
    double change;
} stock_t;

stock_t stocks[MAX_STOCKS];
int num_stocks = 0;

void print_stock(stock_t *stock) {
    printf("%s: $%.2f (%.2f%%)\n", stock->name, stock->price, stock->change);
}

void print_stocks() {
    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }
}

int main() {
    // Initialize the list of stocks
    strcpy(stocks[0].name, "Apple");
    stocks[0].price = 123.45;
    stocks[0].change = 1.23;

    strcpy(stocks[1].name, "Microsoft");
    stocks[1].price = 98.76;
    stocks[1].change = -2.34;

    strcpy(stocks[2].name, "Amazon");
    stocks[2].price = 112.34;
    stocks[2].change = 3.45;

    num_stocks = 3;

    // Print the initial list of stocks
    printf("Initial stock prices:\n");
    print_stocks();

    // Simulate price changes
    for (int i = 0; i < num_stocks; i++) {
        stocks[i].price += (rand() % 10) / 10.0;
        stocks[i].change = (stocks[i].price - stocks[i].price) / stocks[i].price * 100;
    }

    // Print the updated list of stocks
    printf("\nUpdated stock prices:\n");
    print_stocks();

    return 0;
}