//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 20
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[10];
    float price;
    int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, float price, int quantity) {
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
    printf("\nName\tSymbol\tPrice\tQuantity\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%s\t%.2f\t%d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
    }
}

void buy_stock(char* symbol, int quantity) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].quantity += quantity;
            printf("%s bought successfully.\n", symbol);
            break;
        }
    }
}

void sell_stock(char* symbol, int quantity) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            if (stocks[i].quantity >= quantity) {
                stocks[i].quantity -= quantity;
                printf("%s sold successfully.\n", symbol);
            } else {
                printf("Not enough %s in stock.\n", symbol);
            }
            break;
        }
    }
}

int main() {
    add_stock("Apple", "AAPL", 150.00, 1000);
    add_stock("Google", "GOOG", 1200.00, 500);
    add_stock("Amazon", "AMZN", 1700.00, 800);

    display_stocks();

    buy_stock("AAPL", 200);
    sell_stock("GOOG", 100);

    display_stocks();

    return 0;
}