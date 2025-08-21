//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Claude Shannon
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
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks;

void add_stock(char* name, char* symbol, double price, int quantity) {
    num_stocks++;
    strcpy(stocks[num_stocks-1].name, name);
    strcpy(stocks[num_stocks-1].symbol, symbol);
    stocks[num_stocks-1].price = price;
    stocks[num_stocks-1].quantity = quantity;
}

void remove_stock(int index) {
    num_stocks--;
    for(int i=index; i<num_stocks; i++) {
        strcpy(stocks[i].name, stocks[i+1].name);
        strcpy(stocks[i].symbol, stocks[i+1].symbol);
        stocks[i].price = stocks[i+1].price;
        stocks[i].quantity = stocks[i+1].quantity;
    }
}

void display_stocks() {
    printf("Name\tSymbol\tPrice\tQuantity\n");
    for(int i=0; i<num_stocks; i++) {
        printf("%-20s\t%-10s\t%.2f\t%d\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    add_stock("Apple", "AAPL", 150.00, 100);
    add_stock("Google", "GOOG", 1200.00, 50);
    add_stock("Microsoft", "MSFT", 300.00, 200);

    display_stocks();

    remove_stock(1);

    display_stocks();

    return 0;
}