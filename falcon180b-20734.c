//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
} Stock;

Stock stocks[MAX_STOCKS];

int num_stocks = 0;

void add_stock(char* name, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Too many stocks.\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
    stocks[num_stocks].price = price;

    num_stocks++;
}

void remove_stock(int index) {
    if (index >= num_stocks || index < 0) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    num_stocks--;

    for (int i = index; i < num_stocks; i++) {
        strcpy(stocks[i].name, stocks[i+1].name);
        stocks[i].price = stocks[i+1].price;
    }
}

void update_stock(int index, char* name, double price) {
    if (index >= num_stocks || index < 0) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    strncpy(stocks[index].name, name, MAX_NAME_LEN);
    stocks[index].price = price;
}

void print_stocks() {
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s $%.2f\n", stocks[i].name, stocks[i].price);
    }
}

int main() {
    add_stock("AAPL", 200.00);
    add_stock("MSFT", 150.00);
    add_stock("GOOG", 1000.00);

    print_stocks();

    remove_stock(1);

    print_stocks();

    update_stock(0, "APPLE", 210.00);

    print_stocks();

    return 0;
}