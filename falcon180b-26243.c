//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 20
#define MAX_DATE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    char date[MAX_DATE_LEN];
} Stock;

int num_stocks = 0;
Stock stocks[MAX_STOCKS];

void add_stock(char *name, char *symbol, double price, char *date) {
    if (num_stocks >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    strcpy(stocks[num_stocks].date, date);

    num_stocks++;
}

void display_stocks() {
    printf("Name\tSymbol\tPrice\tDate\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t%.2f\t%s\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].date);
    }
}

int main() {
    srand(time(NULL));

    add_stock("Acme Corp.", "ACME", 50.0, "2022-01-01");
    add_stock("Beta Inc.", "BETA", 100.0, "2022-02-01");
    add_stock("Gamma Ltd.", "GAMMA", 75.0, "2022-03-01");

    display_stocks();

    return 0;
}