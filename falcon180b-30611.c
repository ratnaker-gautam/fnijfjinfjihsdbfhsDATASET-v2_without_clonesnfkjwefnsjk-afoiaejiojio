//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void add_stock(Stock* new_stock) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }
    memcpy(&stocks[num_stocks], new_stock, sizeof(Stock));
    num_stocks++;
}

void remove_stock(char* symbol) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            memmove(&stocks[i], &stocks[i+1], sizeof(Stock) * (num_stocks - i - 1));
            num_stocks--;
            break;
        }
    }
}

void update_stock(char* symbol, double new_price, int new_quantity) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = new_price;
            stocks[i].quantity = new_quantity;
            break;
        }
    }
}

void print_stocks() {
    int i;
    for (i = 0; i < num_stocks; i++) {
        printf("%s (%s) - $%.2f - %d shares\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    Stock apple = {"Apple Inc.", "AAPL", 145.67, 100};
    Stock google = {"Alphabet Inc.", "GOOG", 1145.89, 50};
    Stock amazon = {"Amazon.com Inc.", "AMZN", 3421.45, 25};

    add_stock(&apple);
    add_stock(&google);
    add_stock(&amazon);

    print_stocks();

    remove_stock("GOOG");

    print_stocks();

    update_stock("AAPL", 150.00, 75);

    print_stocks();

    return 0;
}