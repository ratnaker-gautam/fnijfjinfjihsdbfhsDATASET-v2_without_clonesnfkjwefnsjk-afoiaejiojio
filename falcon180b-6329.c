//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 20
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, float price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LENGTH);
    stocks[num_stocks].price = price;
    num_stocks++;
}

void remove_stock(int index) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    num_stocks--;
    for (int i = index; i < num_stocks; i++) {
        stocks[i] = stocks[i+1];
    }
}

void update_stock_price(int index, float new_price) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    stocks[index].price = new_price;
}

void display_stocks() {
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f\n", stocks[i].name, stocks[i].price);
    }
}

int main() {
    add_stock("Apple", 150.00);
    add_stock("Google", 1000.00);
    add_stock("Microsoft", 200.00);

    display_stocks();

    update_stock_price(0, 175.00);

    display_stocks();

    remove_stock(2);

    display_stocks();

    return 0;
}