//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    char price[MAX_PRICE_LEN];
} stock;

void add_stock(stock *stocks, int num_stocks, char *name, char *symbol, char *price) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            printf("Stock already exists.\n");
            return;
        }
    }
    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    strcpy(stocks[num_stocks].price, price);
    num_stocks++;
}

void remove_stock(stock *stocks, int num_stocks, char *symbol) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            for (int j = i; j < num_stocks - 1; j++) {
                stocks[j] = stocks[j + 1];
            }
            num_stocks--;
            return;
        }
    }
    printf("Stock not found.\n");
}

void display_stocks(stock *stocks, int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        printf("%s (%s) - $%.2f\n", stocks[i].name, stocks[i].symbol, atof(stocks[i].price));
    }
}

int main() {
    stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    add_stock(stocks, num_stocks, "Apple", "AAPL", "150.12");
    add_stock(stocks, num_stocks, "Google", "GOOG", "1000.00");
    add_stock(stocks, num_stocks, "Microsoft", "MSFT", "250.56");

    display_stocks(stocks, num_stocks);

    remove_stock(stocks, num_stocks, "AAPL");

    display_stocks(stocks, num_stocks);

    return 0;
}