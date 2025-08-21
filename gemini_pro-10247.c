//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 30
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    float price;
    float change;
} Stock;

int num_stocks = 0;
Stock stocks[MAX_STOCKS];

void add_stock(char *name, char *symbol, float price, float change) {
    if (num_stocks < MAX_STOCKS) {
        strcpy(stocks[num_stocks].name, name);
        strcpy(stocks[num_stocks].symbol, symbol);
        stocks[num_stocks].price = price;
        stocks[num_stocks].change = change;
        num_stocks++;
    } else {
        printf("Error: Too many stocks. Cannot add %s.\n", name);
    }
}

void remove_stock(char *name) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            break;
        }
    }

    if (i < num_stocks) {
        for (i; i < num_stocks - 1; i++) {
            stocks[i] = stocks[i + 1];
        }
        num_stocks--;
    } else {
        printf("Error: Stock %s not found.\n", name);
    }
}

void print_stocks() {
    int i;
    printf("Stocks:\n");
    for (i = 0; i < num_stocks; i++) {
        printf("%s (%s): $%.2f (%.2f%%)\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].change);
    }
}

void find_stock(char *name) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            printf("Stock %s found:\n", name);
            printf("Name: %s\n", stocks[i].name);
            printf("Symbol: %s\n", stocks[i].symbol);
            printf("Price: $%.2f\n", stocks[i].price);
            printf("Change: %.2f%%\n", stocks[i].change);
            return;
        }
    }

    printf("Stock %s not found.\n", name);
}

int main() {
    add_stock("Apple", "AAPL", 120.00, 1.00);
    add_stock("Microsoft", "MSFT", 90.00, 0.50);
    add_stock("Amazon", "AMZN", 100.00, -1.00);
    add_stock("Alphabet", "GOOGL", 140.00, 2.00);
    add_stock("Tesla", "TSLA", 200.00, 3.00);

    print_stocks();

    printf("\n");

    find_stock("Apple");
    find_stock("Google");

    printf("\n");

    remove_stock("Tesla");
    print_stocks();

    return 0;
}