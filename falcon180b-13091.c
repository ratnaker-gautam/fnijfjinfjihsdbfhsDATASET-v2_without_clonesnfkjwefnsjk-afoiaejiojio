//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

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
    char price[MAX_PRICE_LEN];
    char volume[MAX_VOLUME_LEN];
    char change[MAX_CHANGE_LEN];
    char percent_change[MAX_PERCENT_CHANGE_LEN];
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char *name, char *symbol, char *price, char *volume, char *change, char *percent_change) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }
    
    int i;
    for (i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            printf("Error: Duplicate stock symbol.\n");
            return;
        }
    }
    
    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    strcpy(stocks[num_stocks].price, price);
    strcpy(stocks[num_stocks].volume, volume);
    strcpy(stocks[num_stocks].change, change);
    strcpy(stocks[num_stocks].percent_change, percent_change);
    
    num_stocks++;
}

void print_stocks() {
    printf("Name\tSymbol\tPrice\tVolume\tChange\t% Change\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s\t%-10s\t%-10s\t%-10s\t%-10s\t%-10s\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].volume, stocks[i].change, stocks[i].percent_change);
    }
}

int main() {
    add_stock("Apple Inc.", "AAPL", "145.09", "17.45M", "1.49", "1.03%");
    add_stock("Amazon.com Inc.", "AMZN", "3455.22", "3.48M", "-7.15", "-0.21%");
    add_stock("Facebook Inc.", "FB", "277.14", "15.17M", "0.47", "0.17%");
    add_stock("Google Inc.", "GOOGL", "2491.05", "1.19M", "2.59", "0.10%");
    add_stock("Microsoft Corporation", "MSFT", "305.84", "22.92M", "1.12", "0.37%");
    
    print_stocks();
    
    return 0;
}