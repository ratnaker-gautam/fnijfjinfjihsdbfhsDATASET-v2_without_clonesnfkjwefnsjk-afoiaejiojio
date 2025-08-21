//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
} stock_t;

stock_t stocks[MAX_STOCKS];
int num_stocks;

void add_stock(const char* name, double price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    num_stocks++;
}

int search_stock(const char* name) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void update_price(int index, double new_price) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    stocks[index].price = new_price;
}

void print_stocks() {
    printf("Name\tPrice\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%.2f\n", stocks[i].name, stocks[i].price);
    }
}

int main() {
    add_stock("AAPL", 150.00);
    add_stock("GOOG", 1000.00);
    add_stock("MSFT", 200.00);

    print_stocks();

    update_price(0, 160.00);

    print_stocks();

    return 0;
}