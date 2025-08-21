//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPANIES 100
#define MAX_STOCK_NAME_LENGTH 20

typedef struct {
    char name[MAX_STOCK_NAME_LENGTH];
    double price;
} Stock;

Stock stocks[MAX_COMPANIES];
int num_stocks = 0;

void add_stock(char* name, double price) {
    if (num_stocks >= MAX_COMPANIES) {
        printf("Error: Too many stocks.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    num_stocks++;
}

void update_stock_price(char* name, double price) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].price = price;
            break;
        }
    }
}

void print_stocks() {
    printf("Name\tPrice\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%.2f\n", stocks[i].name, stocks[i].price);
    }
}

int main() {
    add_stock("Apple", 150.00);
    add_stock("Google", 1000.00);
    add_stock("Microsoft", 200.00);

    print_stocks();

    update_stock_price("Google", 1200.00);

    print_stocks();

    return 0;
}