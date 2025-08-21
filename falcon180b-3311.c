//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks;

void add_stock(char *name, char *symbol, double price, int quantity) {
    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    stocks[num_stocks].quantity = quantity;
    num_stocks++;
}

void remove_stock(int index) {
    if (index >= 0 && index < num_stocks) {
        num_stocks--;
        for (int i = index; i < num_stocks; i++) {
            stocks[i] = stocks[i + 1];
        }
    }
}

void update_stock(int index, char *name, char *symbol, double price, int quantity) {
    if (index >= 0 && index < num_stocks) {
        strcpy(stocks[index].name, name);
        strcpy(stocks[index].symbol, symbol);
        stocks[index].price = price;
        stocks[index].quantity = quantity;
    }
}

void display_stocks() {
    printf("Name\tSymbol\tPrice\tQuantity\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s %-10s $%.2f %d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    add_stock("Apple", "AAPL", 150.50, 100);
    add_stock("Google", "GOOG", 1200.50, 50);
    add_stock("Microsoft", "MSFT", 110.25, 200);

    display_stocks();

    update_stock(0, "Apple Inc.", "AAPL", 152.50, 75);

    display_stocks();

    remove_stock(2);

    display_stocks();

    return 0;
}