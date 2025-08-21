//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    float price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char *name, char *symbol, float price, int quantity) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    stocks[num_stocks].quantity = quantity;

    num_stocks++;
}

void remove_stock(char *symbol) {
    int i;

    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            num_stocks--;

            if (i < num_stocks) {
                memmove(&stocks[i], &stocks[i + 1], sizeof(Stock) * (num_stocks - i));
            }

            break;
        }
    }
}

void update_stock(char *symbol, float price, int quantity) {
    int i;

    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            stocks[i].quantity = quantity;

            break;
        }
    }
}

void display_stocks() {
    int i;

    for (i = 0; i < num_stocks; i++) {
        printf("%s (%s) - Price: $%.2f - Quantity: %d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);

    printf("Current date and time: %s\n", asctime(tm_now));

    add_stock("Apple Inc.", "AAPL", 150.00, 100);
    add_stock("Microsoft Corporation", "MSFT", 250.00, 50);
    add_stock("Amazon.com Inc.", "AMZN", 3500.00, 10);

    display_stocks();

    remove_stock("AAPL");

    display_stocks();

    update_stock("MSFT", 300.00, 75);

    display_stocks();

    return 0;
}