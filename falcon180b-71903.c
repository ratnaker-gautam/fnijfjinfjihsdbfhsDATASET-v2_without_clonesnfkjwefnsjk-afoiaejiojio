//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10
#define MAX_VOLUME_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    char price[MAX_PRICE_LEN];
    char volume[MAX_VOLUME_LEN];
} stock_t;

stock_t stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, char* price, char* volume) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Cannot add more stocks.\n");
        return;
    }
    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    strcpy(stocks[num_stocks].price, price);
    strcpy(stocks[num_stocks].volume, volume);
    num_stocks++;
}

void print_stocks() {
    printf("Name\tSymbol\tPrice\tVolume\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s %-10s %-10s %-10s\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].volume);
    }
}

int main() {
    add_stock("Apple", "AAPL", "123.45", "100");
    add_stock("Google", "GOOG", "345.67", "200");
    add_stock("Amazon", "AMZN", "456.78", "300");
    add_stock("Facebook", "FB", "567.89", "400");
    add_stock("Netflix", "NFLX", "678.90", "500");

    print_stocks();

    return 0;
}