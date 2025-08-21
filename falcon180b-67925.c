//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_STOCK_NAME_LEN 50
#define MAX_STOCK_SYMBOL_LEN 10

typedef struct {
    char name[MAX_STOCK_NAME_LEN];
    char symbol[MAX_STOCK_SYMBOL_LEN];
    double price;
    int quantity;
} stock_t;

void read_stocks_from_file(stock_t stocks[]) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("stocks.txt", "r");

    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (i >= MAX_STOCKS) {
            printf("Error: Too many stocks in file\n");
            exit(1);
        }

        strcpy(stocks[i].name, line);
        i++;
    }

    fclose(fp);
}

void display_stocks(stock_t stocks[]) {
    int i;

    for (i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].name[0]!= '\0') {
            printf("Name: %s\nSymbol: %s\nPrice: $%.2f\nQuantity: %d\n\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].quantity);
        }
    }
}

int main() {
    stock_t stocks[MAX_STOCKS];

    read_stocks_from_file(stocks);
    display_stocks(stocks);

    return 0;
}