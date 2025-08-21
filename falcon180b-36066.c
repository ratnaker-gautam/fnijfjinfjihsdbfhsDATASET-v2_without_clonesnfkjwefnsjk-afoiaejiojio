//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    time_t last_update;
} stock_t;

void add_stock(stock_t stocks[], int num_stocks, char* name, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            printf("Stock already exists.\n");
            return;
        }
    }

    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    stocks[num_stocks].last_update = time(NULL);

    num_stocks++;
}

void update_stock_price(stock_t stocks[], int num_stocks, char* name, double price) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].price = price;
            stocks[i].last_update = time(NULL);
            return;
        }
    }

    printf("Stock not found.\n");
}

void display_stocks(stock_t stocks[], int num_stocks) {
    printf("Name\tPrice\tLast Update\n");

    int i;
    for (i = 0; i < num_stocks; i++) {
        printf("%-20s $%.2f %s", stocks[i].name, stocks[i].price, ctime(&stocks[i].last_update));
    }
}

int main() {
    stock_t stocks[MAX_STOCKS];
    int num_stocks = 0;

    add_stock(stocks, num_stocks, "Apple", 150.50);
    add_stock(stocks, num_stocks, "Microsoft", 105.75);
    add_stock(stocks, num_stocks, "Google", 600.25);

    display_stocks(stocks, num_stocks);

    update_stock_price(stocks, num_stocks, "Apple", 152.00);

    display_stocks(stocks, num_stocks);

    return 0;
}