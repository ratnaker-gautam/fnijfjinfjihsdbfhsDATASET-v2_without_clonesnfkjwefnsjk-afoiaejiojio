//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, double price, int quantity) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Sorry, cannot add more stocks.\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LENGTH);
    stocks[num_stocks].price = price;
    stocks[num_stocks].quantity = quantity;

    num_stocks++;
}

void remove_stock(int index) {
    if (index < 0 || index >= num_stocks) {
        printf("Invalid stock index.\n");
        return;
    }

    num_stocks--;
    for (int i = index; i < num_stocks; i++) {
        stocks[i] = stocks[i+1];
    }
}

void update_stock(int index, double new_price, int new_quantity) {
    if (index < 0 || index >= num_stocks) {
        printf("Invalid stock index.\n");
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
    add_stock("AAPL", 150.00, 1000);
    add_stock("MSFT", 200.00, 500);
    add_stock("GOOG", 1000.00, 250);

    display_stocks();

    remove_stock(1);

    display_stocks();

    update_stock(0, 175.00, 750);

    display_stocks();

    return 0;
}