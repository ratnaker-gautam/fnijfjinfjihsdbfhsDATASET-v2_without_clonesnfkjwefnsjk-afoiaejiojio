//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME 50
#define MAX_PRICE 50

typedef struct {
    char name[MAX_NAME];
    float price;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks;

void add_stock(char* name, float price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME);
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
        strcpy(stocks[i].name, stocks[i + 1].name);
        stocks[i].price = stocks[i + 1].price;
    }
}

void update_stock(int index, char* name, float price) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    strncpy(stocks[index].name, name, MAX_NAME);
    stocks[index].price = price;
}

void display_stocks() {
    printf("Name\tPrice\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%.2f\n", stocks[i].name, stocks[i].price);
    }
}

int main() {
    num_stocks = 0;

    add_stock("Apple", 150.00);
    add_stock("Google", 1000.00);
    add_stock("Microsoft", 200.00);

    display_stocks();

    remove_stock(1);

    display_stocks();

    update_stock(0, "Alphabet", 1200.00);

    display_stocks();

    return 0;
}