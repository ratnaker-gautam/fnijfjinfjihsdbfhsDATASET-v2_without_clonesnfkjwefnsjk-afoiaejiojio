//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_STOCK_NAME_LEN 20
#define MAX_STOCK_SYMBOL_LEN 10

typedef struct {
    char name[MAX_STOCK_NAME_LEN];
    char symbol[MAX_STOCK_SYMBOL_LEN];
    double price;
} stock_t;

stock_t stocks[MAX_STOCKS];

int num_stocks = 0;

void add_stock(char* name, char* symbol, double price) {
    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    num_stocks++;
}

void display_stocks() {
    printf("Name\tSymbol\tPrice\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%-10s\t$%.2f\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }
}

void search_stock(char* query) {
    int found = 0;
    for (int i = 0; i < num_stocks; i++) {
        if (strcasecmp(query, stocks[i].name) == 0 || strcasecmp(query, stocks[i].symbol) == 0) {
            printf("Found stock:\n");
            printf("Name: %s\n", stocks[i].name);
            printf("Symbol: %s\n", stocks[i].symbol);
            printf("Price: $%.2f\n", stocks[i].price);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Stock not found.\n");
    }
}

void main() {
    add_stock("Apple Inc.", "AAPL", 150.00);
    add_stock("Microsoft Corporation", "MSFT", 100.00);
    add_stock("Tesla, Inc.", "TSLA", 600.00);
    add_stock("Amazon.com, Inc.", "AMZN", 3000.00);
    add_stock("Google LLC", "GOOG", 2000.00);
    add_stock("Facebook, Inc.", "FB", 250.00);
    add_stock("Netflix, Inc.", "NFLX", 500.00);
    add_stock("The Coca-Cola Company", "KO", 50.00);
    add_stock("McDonald's Corporation", "MCD", 200.00);
    add_stock("Walmart Inc.", "WMT", 150.00);

    display_stocks();

    char query[MAX_STOCK_NAME_LEN];
    printf("Enter a stock name or symbol to search: ");
    scanf("%s", query);
    search_stock(query);
}