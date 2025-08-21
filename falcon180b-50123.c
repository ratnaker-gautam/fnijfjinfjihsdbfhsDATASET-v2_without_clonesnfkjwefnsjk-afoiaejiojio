//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, double price, int quantity) {
    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    stocks[num_stocks].quantity = quantity;
    num_stocks++;
}

void display_stocks() {
    printf("Name\tPrice\tQuantity\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%.2f\t%d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

void buy_stock(char* name, int quantity) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            if (stocks[i].quantity >= quantity) {
                stocks[i].quantity -= quantity;
                printf("Bought %d shares of %s at $%.2f\n", quantity, name, stocks[i].price);
            } else {
                printf("Not enough shares available to buy.\n");
            }
            return;
        }
    }
    printf("Stock not found.\n");
}

void sell_stock(char* name, int quantity) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            if (stocks[i].quantity >= quantity) {
                stocks[i].quantity -= quantity;
                printf("Sold %d shares of %s at $%.2f\n", quantity, name, stocks[i].price);
            } else {
                printf("Not enough shares available to sell.\n");
            }
            return;
        }
    }
    printf("Stock not found.\n");
}

int main() {
    add_stock("AAPL", 150.00, 1000);
    add_stock("GOOG", 1000.00, 500);
    add_stock("MSFT", 200.00, 2000);
    display_stocks();

    buy_stock("AAPL", 50);
    sell_stock("GOOG", 100);
    display_stocks();

    return 0;
}