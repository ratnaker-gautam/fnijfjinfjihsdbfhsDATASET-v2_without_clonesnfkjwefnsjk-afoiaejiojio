//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10
#define MAX_VOLUME_LEN 10
#define MAX_CHANGE_LEN 10
#define MAX_PERCENT_CHANGE_LEN 10
#define MAX_LAST_UPDATED_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int volume;
    double change;
    double percent_change;
    char last_updated[MAX_LAST_UPDATED_LEN];
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char *name, char *symbol, double price, int volume, double change, double percent_change, char *last_updated) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }
    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    stocks[num_stocks].volume = volume;
    stocks[num_stocks].change = change;
    stocks[num_stocks].percent_change = percent_change;
    strcpy(stocks[num_stocks].last_updated, last_updated);
    num_stocks++;
}

void print_stock(int index) {
    if (index < 0 || index >= num_stocks) {
        printf("Error: Invalid stock index.\n");
        return;
    }
    printf("Name: %s\n", stocks[index].name);
    printf("Symbol: %s\n", stocks[index].symbol);
    printf("Price: $%.2f\n", stocks[index].price);
    printf("Volume: %d\n", stocks[index].volume);
    printf("Change: $%.2f (%.2f%%)\n", stocks[index].change, stocks[index].percent_change);
    printf("Last updated: %s\n", stocks[index].last_updated);
}

void print_stocks() {
    printf("Stocks:\n");
    for (int i = 0; i < num_stocks; i++) {
        print_stock(i);
    }
}

int main() {
    add_stock("Apple Inc.", "AAPL", 145.22, 5000000, 0.32, 0.22, "2021-07-22 16:00:00");
    add_stock("Microsoft Corporation", "MSFT", 279.67, 4000000, -0.18, -0.06, "2021-07-22 16:00:00");
    add_stock("Amazon.com Inc.", "AMZN", 3456.78, 2000000, 1.23, 0.04, "2021-07-22 16:00:00");
    print_stocks();
    return 0;
}