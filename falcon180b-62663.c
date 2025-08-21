//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_STOCKS 50
#define MAX_NAME 100
#define MAX_PRICE 10
#define MAX_QUANTITY 10

struct stock {
    char name[MAX_NAME];
    double price;
    int quantity;
};

struct stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, double price, int quantity) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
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
        strcpy(stocks[i].name, stocks[i+1].name);
        stocks[i].price = stocks[i+1].price;
        stocks[i].quantity = stocks[i+1].quantity;
    }
}

void update_stock(int index, double price, int quantity) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    stocks[index].price = price;
    stocks[index].quantity = quantity;
}

void display_stocks() {
    printf("Name\tPrice\tQuantity\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%.2f\t%d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    add_stock("Apple", 100.00, 10);
    add_stock("Google", 200.00, 5);
    add_stock("Microsoft", 300.00, 2);

    display_stocks();

    remove_stock(1);

    display_stocks();

    update_stock(0, 150.00, 8);

    display_stocks();

    return 0;
}