//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_STOCKS 100

typedef struct {
    char name[20];
    double price;
    int qty;
} STOCK;

STOCK stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, double price, int qty) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }
    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    stocks[num_stocks].qty = qty;
    num_stocks++;
}

void update_stock(int index, double price, int qty) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }
    stocks[index].price = price;
    stocks[index].qty = qty;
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
        stocks[i].qty = stocks[i+1].qty;
    }
}

void print_stocks() {
    printf("Name\tPrice\tQuantity\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%.2f\t%d\n", stocks[i].name, stocks[i].price, stocks[i].qty);
    }
}

int main() {
    srand(time(NULL));
    add_stock("AAPL", 150.00, 100);
    add_stock("GOOG", 1000.00, 50);
    add_stock("MSFT", 200.00, 200);
    print_stocks();
    update_stock(0, 160.00, 75);
    remove_stock(2);
    print_stocks();
    return 0;
}