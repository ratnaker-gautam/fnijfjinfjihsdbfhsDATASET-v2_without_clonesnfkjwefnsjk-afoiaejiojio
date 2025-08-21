//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: maximum number of stocks reached\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    num_stocks++;
}

int find_stock_index(char* symbol) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            return i;
        }
    }
    return -1;
}

void print_stocks() {
    printf("Name\tSymbol\tPrice\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t%.2f\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }
}

int main() {
    add_stock("Apple", "AAPL", 150.50);
    add_stock("Google", "GOOG", 1000.00);
    add_stock("Microsoft", "MSFT", 200.25);

    print_stocks();

    return 0;
}