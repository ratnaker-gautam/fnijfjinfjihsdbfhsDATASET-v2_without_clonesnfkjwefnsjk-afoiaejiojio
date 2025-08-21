//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char *name, char *symbol, double price, int quantity) {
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

void display_stocks() {
    printf("Name\tSymbol\tPrice\tQuantity\n");

    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s", stocks[i].name);
        printf("%-10s", stocks[i].symbol);
        printf("%-10.2f", stocks[i].price);
        printf("%-10d", stocks[i].quantity);
        printf("\n");
    }
}

void search_stock(char *query) {
    query = tolower(query);

    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].name, query) == 0 || strcmp(stocks[i].symbol, query) == 0) {
            printf("Stock found:\n");
            printf("Name: %s\n", stocks[i].name);
            printf("Symbol: %s\n", stocks[i].symbol);
            printf("Price: $%.2f\n", stocks[i].price);
            printf("Quantity: %d\n", stocks[i].quantity);
        }
    }
}

int main() {
    add_stock("Apple Inc.", "AAPL", 150.00, 1000);
    add_stock("Microsoft Corporation", "MSFT", 200.00, 500);
    add_stock("Amazon.com Inc.", "AMZN", 3000.00, 200);

    display_stocks();

    search_stock("aapl");
    search_stock("MSFT");
    search_stock("AMZN");

    return 0;
}