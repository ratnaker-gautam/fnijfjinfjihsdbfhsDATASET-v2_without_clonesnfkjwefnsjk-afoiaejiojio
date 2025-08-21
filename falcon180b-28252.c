//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 10
#define MAX_PRICE_LENGTH 10
#define MAX_VOLUME_LENGTH 10

struct stock {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double price;
    int volume;
};

struct stock stocks[MAX_STOCKS];

int num_stocks = 0;

void add_stock(char* name, char* symbol, double price, int volume) {
    stocks[num_stocks].name[0] = '\0';
    stocks[num_stocks].symbol[0] = '\0';
    stocks[num_stocks].price = 0;
    stocks[num_stocks].volume = 0;

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LENGTH);
    strncpy(stocks[num_stocks].symbol, symbol, MAX_SYMBOL_LENGTH);
    stocks[num_stocks].price = price;
    stocks[num_stocks].volume = volume;

    num_stocks++;
}

void print_stocks() {
    printf("Name\tSymbol\tPrice\tVolume\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t%.2f\t%d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].volume);
    }
}

int main() {
    add_stock("Apple", "AAPL", 139.23, 10000);
    add_stock("Amazon", "AMZN", 3412.34, 5000);
    add_stock("Google", "GOOG", 2272.78, 8000);

    print_stocks();

    return 0;
}