//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10
#define MAX_VOLUME_LEN 10
#define MAX_CHANGE_LEN 10
#define MAX_PERCENT_CHANGE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int volume;
    double change;
    double percent_change;
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char* name, char* symbol, double price, int volume, double change, double percent_change) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached\n");
        return;
    }

    strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
    strncpy(stocks[num_stocks].symbol, symbol, MAX_SYMBOL_LEN);
    stocks[num_stocks].price = price;
    stocks[num_stocks].volume = volume;
    stocks[num_stocks].change = change;
    stocks[num_stocks].percent_change = percent_change;

    num_stocks++;
}

void print_stocks() {
    printf("Name\tSymbol\tPrice\tVolume\tChange\t% Change\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%-10s\t%10.2f\t%10d\t%10.2f\t%10.2f%%\n",
               stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].volume, stocks[i].change, stocks[i].percent_change);
    }
}

int main() {
    add_stock("Apple Inc.", "AAPL", 150.00, 5000000, 2.50, 1.70);
    add_stock("Microsoft Corporation", "MSFT", 200.00, 3000000, -1.00, -0.50);
    add_stock("Amazon.com Inc.", "AMZN", 3000.00, 1000000, 50.00, 1.70);

    print_stocks();

    return 0;
}