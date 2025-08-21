//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char *name, float price) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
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
        strcpy(stocks[i].name, stocks[i+1].name);
        stocks[i].price = stocks[i+1].price;
    }
}

void update_stock(int index, float price) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    stocks[index].price = price;
}

void display_stocks() {
    printf("Name\tPrice\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%.2f\n", stocks[i].name, stocks[i].price);
    }
}

int main() {
    srand(time(NULL));

    add_stock("Apple", 200.50);
    add_stock("Google", 1000.00);
    add_stock("Microsoft", 150.25);

    display_stocks();

    remove_stock(1);

    display_stocks();

    update_stock(0, 210.75);

    display_stocks();

    return 0;
}