//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100

typedef struct {
    char name[50];
    float price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char *name, float price, int quantity) {
    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    stocks[num_stocks].quantity = quantity;
    num_stocks++;
}

void print_stocks() {
    printf("Stock Market Tracker\n");
    printf("====================\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f (%d shares)\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

void buy_stock(char *name, float price, int quantity) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].quantity += quantity;
            stocks[i].price = price;
            printf("Bought %d shares of %s at $%.2f\n", quantity, name, price);
            return;
        }
    }

    printf("Stock not found\n");
}

void sell_stock(char *name, float price, int quantity) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            if (stocks[i].quantity >= quantity) {
                stocks[i].quantity -= quantity;
                stocks[i].price = price;
                printf("Sold %d shares of %s at $%.2f\n", quantity, name, price);
                return;
            } else {
                printf("Not enough shares to sell\n");
                return;
            }
        }
    }

    printf("Stock not found\n");
}

int main() {
    add_stock("Apple", 120.00, 100);
    add_stock("Google", 110.00, 200);
    add_stock("Amazon", 100.00, 300);
    add_stock("Tesla", 90.00, 400);
    add_stock("Nvidia", 80.00, 500);

    print_stocks();

    buy_stock("Apple", 125.00, 50);
    sell_stock("Google", 105.00, 100);

    print_stocks();

    return 0;
}