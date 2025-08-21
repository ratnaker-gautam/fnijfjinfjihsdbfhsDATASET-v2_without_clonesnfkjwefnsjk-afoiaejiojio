//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 50
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks;

void add_stock(Stock* s) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }
    strcpy(stocks[num_stocks].name, s->name);
    strcpy(stocks[num_stocks].symbol, s->symbol);
    stocks[num_stocks].price = s->price;
    stocks[num_stocks].quantity = s->quantity;
    num_stocks++;
}

void remove_stock(char* symbol) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            num_stocks--;
            break;
        }
    }
    if (i < num_stocks) {
        memmove(&stocks[i], &stocks[i+1], sizeof(Stock) * (num_stocks - i - 1));
    }
}

void update_stock(char* symbol, double price, int quantity) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            stocks[i].quantity = quantity;
            break;
        }
    }
}

void print_stocks() {
    int i;
    for (i = 0; i < num_stocks; i++) {
        printf("%s (%s) - Price: $%.2f - Quantity: %d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    Stock s1 = {"Apple Inc.", "AAPL", 150.00, 100};
    Stock s2 = {"Microsoft Corporation", "MSFT", 200.00, 50};
    add_stock(&s1);
    add_stock(&s2);
    print_stocks();
    update_stock("AAPL", 160.00, 75);
    print_stocks();
    remove_stock("MSFT");
    print_stocks();
    return 0;
}