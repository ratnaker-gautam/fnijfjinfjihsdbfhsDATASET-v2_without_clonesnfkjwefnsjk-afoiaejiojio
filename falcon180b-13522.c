//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks;

void initialize() {
    num_stocks = 0;
}

void add_stock(char* name, double price, int quantity) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Cannot add more stocks.\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
    stocks[num_stocks].price = price;
    stocks[num_stocks].quantity = quantity;

    num_stocks++;
}

void remove_stock(int index) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    num_stocks--;

    for (int i = index; i < num_stocks; i++) {
        strcpy(stocks[i].name, stocks[i + 1].name);
        stocks[i].price = stocks[i + 1].price;
        stocks[i].quantity = stocks[i + 1].quantity;
    }
}

void update_stock(int index, double new_price, int new_quantity) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    stocks[index].price = new_price;
    stocks[index].quantity = new_quantity;
}

void display_stocks() {
    printf("Name\tPrice\tQuantity\n");

    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%.2f\t%d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    initialize();

    add_stock("Apple", 150.00, 1000);
    add_stock("Google", 1200.00, 500);
    add_stock("Microsoft", 100.00, 2000);

    display_stocks();

    remove_stock(1);

    display_stocks();

    update_stock(0, 200.00, 3000);

    display_stocks();

    return 0;
}