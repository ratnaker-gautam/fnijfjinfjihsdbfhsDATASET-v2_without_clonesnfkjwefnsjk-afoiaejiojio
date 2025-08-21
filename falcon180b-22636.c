//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    time_t updated_at;
} stock_t;

stock_t stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char *name, char *symbol, double price) {
    if (num_stocks == MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    time(&stocks[num_stocks].updated_at);

    num_stocks++;
}

void update_stock(int index, double price) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    stocks[index].price = price;
    time(&stocks[index].updated_at);
}

void print_stocks() {
    printf("Name\tSymbol\tPrice\tLast Updated\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%-10s\t%10.2f\t%s\n", stocks[i].name, stocks[i].symbol, stocks[i].price, ctime(&stocks[i].updated_at));
    }
}

int main() {
    add_stock("Apple", "AAPL", 150.0);
    add_stock("Google", "GOOG", 1000.0);
    add_stock("Microsoft", "MSFT", 200.0);

    print_stocks();

    update_stock(0, 160.0);

    print_stocks();

    return 0;
}