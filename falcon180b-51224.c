//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, float price, int quantity) {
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

void update_stock(int index, float price, int quantity) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    stocks[index].price = price;
    stocks[index].quantity = quantity;
}

void print_stocks() {
    printf("Name\tPrice\tQuantity\n");

    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%.2f\t%d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    add_stock("AAPL", 150.00, 100);
    add_stock("GOOG", 1000.00, 50);
    add_stock("MSFT", 200.00, 200);

    print_stocks();

    remove_stock(1);

    print_stocks();

    update_stock(0, 175.00, 75);

    print_stocks();

    return 0;
}