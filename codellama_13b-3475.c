//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_SYMBOL_LEN 10
#define MAX_NAME_LEN 50

typedef struct {
    char symbol[MAX_SYMBOL_LEN];
    char name[MAX_NAME_LEN];
    float price;
} Stock;

void print_stock_table(Stock stocks[], int num_stocks) {
    printf("Symbol\tName\tPrice\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t%.2f\n", stocks[i].symbol, stocks[i].name, stocks[i].price);
    }
}

void add_stock(Stock stocks[], int *num_stocks, char *symbol, char *name, float price) {
    if (*num_stocks >= MAX_STOCKS) {
        printf("Maximum number of stocks reached. Unable to add new stock.\n");
        return;
    }
    strcpy(stocks[*num_stocks].symbol, symbol);
    strcpy(stocks[*num_stocks].name, name);
    stocks[*num_stocks].price = price;
    *num_stocks += 1;
}

void update_stock(Stock stocks[], int num_stocks, char *symbol, float price) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            stocks[i].price = price;
            return;
        }
    }
    printf("Stock not found.\n");
}

void delete_stock(Stock stocks[], int *num_stocks, char *symbol) {
    for (int i = 0; i < *num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            for (int j = i; j < *num_stocks - 1; j++) {
                stocks[j] = stocks[j + 1];
            }
            *num_stocks -= 1;
            return;
        }
    }
    printf("Stock not found.\n");
}

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    add_stock(stocks, &num_stocks, "AAPL", "Apple Inc.", 123.45);
    add_stock(stocks, &num_stocks, "GOOGL", "Alphabet Inc.", 234.56);
    add_stock(stocks, &num_stocks, "AMZN", "Amazon Inc.", 345.67);
    add_stock(stocks, &num_stocks, "FB", "Facebook Inc.", 456.78);
    add_stock(stocks, &num_stocks, "TSLA", "Tesla Inc.", 567.89);

    print_stock_table(stocks, num_stocks);

    update_stock(stocks, num_stocks, "GOOGL", 250.00);
    update_stock(stocks, num_stocks, "AMZN", 375.00);
    update_stock(stocks, num_stocks, "TSLA", 500.00);

    print_stock_table(stocks, num_stocks);

    delete_stock(stocks, &num_stocks, "FB");

    print_stock_table(stocks, num_stocks);

    return 0;
}