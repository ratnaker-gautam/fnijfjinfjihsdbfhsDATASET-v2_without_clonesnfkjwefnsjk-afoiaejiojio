//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks;

void add_stock(char* name, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
    stocks[num_stocks].price = price;

    num_stocks++;
}

void update_stock_price(int index, double price) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    stocks[index].price = price;
}

void remove_stock(int index) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    num_stocks--;

    for (int i = index; i < num_stocks; i++) {
        strcpy(stocks[i].name, stocks[i+1].name);
        stocks[i].price = stocks[i+1].price;
    }
}

void display_stocks() {
    for (int i = 0; i < num_stocks; i++) {
        printf("%s - $%.2f\n", stocks[i].name, stocks[i].price);
    }
}

int main() {
    add_stock("AAPL", 150.00);
    add_stock("GOOG", 1100.00);
    add_stock("FB", 190.00);

    display_stocks();

    update_stock_price(0, 160.00);

    display_stocks();

    remove_stock(2);

    display_stocks();

    return 0;
}