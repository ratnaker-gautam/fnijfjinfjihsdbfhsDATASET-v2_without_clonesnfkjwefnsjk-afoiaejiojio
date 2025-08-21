//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100

struct Stock {
    char name[20];
    float price;
    int quantity;
};

struct Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, float price, int quantity) {
    if (num_stocks == MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }
    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    stocks[num_stocks].quantity = quantity;
    num_stocks++;
}

void remove_stock(char* name) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            memmove(&stocks[i], &stocks[i+1], sizeof(struct Stock) * (num_stocks - i - 1));
            num_stocks--;
            break;
        }
    }
}

void update_stock(char* name, float price, int quantity) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].price = price;
            stocks[i].quantity = quantity;
            break;
        }
    }
}

void print_stocks() {
    int i;
    for (i = 0; i < num_stocks; i++) {
        printf("%s - Price: $%.2f - Quantity: %d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    add_stock("AAPL", 150.00, 100);
    add_stock("GOOG", 1000.00, 50);
    add_stock("MSFT", 200.00, 200);

    print_stocks();

    update_stock("AAPL", 160.00, 75);

    print_stocks();

    remove_stock("GOOG");

    print_stocks();

    return 0;
}