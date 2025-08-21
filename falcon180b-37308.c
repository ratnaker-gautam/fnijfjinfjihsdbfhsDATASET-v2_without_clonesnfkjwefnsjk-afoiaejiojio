//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_PRICE_LEN];
    double price;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
    strncpy(stocks[num_stocks].symbol, symbol, MAX_PRICE_LEN);
    stocks[num_stocks].price = price;

    num_stocks++;
}

void remove_stock(char* symbol) {
    int i;

    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            num_stocks--;

            if (i < num_stocks) {
                memmove(&stocks[i], &stocks[i+1], sizeof(Stock) * (num_stocks - i));
            }

            break;
        }
    }
}

void update_stock(char* symbol, double price) {
    int i;

    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            break;
        }
    }
}

void display_stocks() {
    int i;

    for (i = 0; i < num_stocks; i++) {
        printf("%-20s %-10s $%.2f\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }
}

int main() {
    add_stock("Apple Inc.", "AAPL", 150.00);
    add_stock("Microsoft Corporation", "MSFT", 250.00);
    add_stock("Amazon.com Inc.", "AMZN", 3000.00);

    display_stocks();

    update_stock("AAPL", 160.00);

    display_stocks();

    remove_stock("AMZN");

    display_stocks();

    return 0;
}