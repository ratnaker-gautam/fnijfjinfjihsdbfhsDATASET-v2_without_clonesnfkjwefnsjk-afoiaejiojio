//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: all-encompassing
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
int num_stocks = 0;

void add_stock(char* name, double price, int quantity) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
    stocks[num_stocks].price = price;
    stocks[num_stocks].quantity = quantity;

    num_stocks++;
}

void update_stock(int index, double price) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    stocks[index].price = price;
}

void buy_stock(int index, int quantity) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    if (stocks[index].quantity < quantity) {
        printf("Error: Not enough stock available.\n");
        return;
    }

    stocks[index].quantity -= quantity;
}

void sell_stock(int index, int quantity) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    if (stocks[index].quantity < quantity) {
        printf("Error: Not enough stock owned.\n");
        return;
    }

    stocks[index].quantity += quantity;
}

void print_stocks() {
    printf("Name\t\tPrice\t\tQuantity\n");

    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%.2f\t\t%d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    add_stock("AAPL", 200.00, 100);
    add_stock("GOOG", 1500.00, 50);

    print_stocks();

    buy_stock(0, 25);
    sell_stock(1, 10);

    print_stocks();

    return 0;
}