//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: curious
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
    time_t timestamp;
} stock_t;

stock_t stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Too many stocks.\n");
        return;
    }
    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    stocks[num_stocks].timestamp = time(NULL);
    num_stocks++;
}

void update_stock(char* symbol, double price) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            stocks[i].timestamp = time(NULL);
            break;
        }
    }
}

void remove_stock(char* symbol) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            memmove(&stocks[i], &stocks[i+1], (num_stocks - i - 1) * sizeof(stock_t));
            num_stocks--;
            break;
        }
    }
}

void print_stocks() {
    int i;
    for (i = 0; i < num_stocks; i++) {
        printf("%s (%s) - $%.2f (%s)\n", stocks[i].name, stocks[i].symbol, stocks[i].price, ctime(&stocks[i].timestamp));
    }
}

int main() {
    add_stock("Apple Inc.", "AAPL", 200.00);
    add_stock("Microsoft Corporation", "MSFT", 150.00);
    add_stock("Amazon.com Inc.", "AMZN", 250.00);
    add_stock("Alphabet Inc.", "GOOG", 300.00);
    print_stocks();
    update_stock("AAPL", 210.00);
    print_stocks();
    remove_stock("MSFT");
    print_stocks();
    return 0;
}