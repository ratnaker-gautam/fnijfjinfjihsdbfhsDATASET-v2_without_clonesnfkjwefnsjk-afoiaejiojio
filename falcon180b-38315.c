//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
} Stock;

void print_stock(Stock s) {
    printf("Name: %s\n", s.name);
    printf("Symbol: %s\n", s.symbol);
    printf("Price: $%.2f\n\n", s.price);
}

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    char input[100];
    while (fgets(input, 100, stdin)) {
        if (num_stocks >= MAX_STOCKS) {
            printf("Error: Maximum number of stocks reached.\n");
            break;
        }

        char *name_start = strtok(input, ",");
        char *symbol_start = strtok(NULL, ",");
        char *price_start = strtok(NULL, ",");

        if (name_start == NULL || symbol_start == NULL || price_start == NULL) {
            printf("Error: Invalid input format.\n");
            continue;
        }

        strcpy(stocks[num_stocks].name, name_start);
        strcpy(stocks[num_stocks].symbol, symbol_start);
        stocks[num_stocks].price = atof(price_start);

        num_stocks++;
    }

    printf("Number of stocks: %d\n", num_stocks);

    for (int i = 0; i < num_stocks; i++) {
        print_stock(stocks[i]);
    }

    return 0;
}