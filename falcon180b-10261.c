//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int quantity;
} stock;

stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, double price, int quantity) {
    stocks[num_stocks].name[0] = '\0';
    strncat(stocks[num_stocks].name, name, MAX_NAME_LEN - 1);
    strncat(stocks[num_stocks].symbol, symbol, MAX_SYMBOL_LEN - 1);
    stocks[num_stocks].price = price;
    stocks[num_stocks].quantity = quantity;
    num_stocks++;
}

void display_stocks() {
    printf("Stock Name\tSymbol\tPrice\tQuantity\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t%.2f\t%d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
    }
}

void buy_stock(char* symbol, int quantity) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].quantity += quantity;
            printf("Bought %d shares of %s\n", quantity, stocks[i].name);
            break;
        }
    }
}

void sell_stock(char* symbol, int quantity) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            if (stocks[i].quantity >= quantity) {
                stocks[i].quantity -= quantity;
                printf("Sold %d shares of %s\n", quantity, stocks[i].name);
            } else {
                printf("Not enough shares of %s available to sell\n", stocks[i].name);
            }
            break;
        }
    }
}

int main() {
    add_stock("Apple", "AAPL", 150.00, 1000);
    add_stock("Google", "GOOG", 1000.00, 500);
    add_stock("Microsoft", "MSFT", 200.00, 2000);

    display_stocks();

    buy_stock("AAPL", 500);
    sell_stock("GOOG", 200);

    display_stocks();

    return 0;
}