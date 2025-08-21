//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10
#define MAX_VOLUME_LEN 10
#define MAX_CHANGE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    float price;
    int volume;
    float change;
} stock_t;

void read_stocks(stock_t* stocks, int num_stocks) {
    FILE* fp = fopen("stocks.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open stocks.txt\n");
        exit(1);
    }

    for (int i = 0; i < num_stocks; i++) {
        if (fscanf(fp, "%s %s %.2f %d %.2f\n", stocks[i].name, stocks[i].symbol, &stocks[i].price, &stocks[i].volume, &stocks[i].change)!= 5) {
            printf("Error: invalid format in stocks.txt\n");
            exit(1);
        }
    }

    fclose(fp);
}

void print_stocks(stock_t* stocks, int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        printf("%-20s %-10s $%.2f %8d $%.2f\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].volume, stocks[i].change);
    }
}

int main() {
    stock_t stocks[MAX_STOCKS];
    int num_stocks = 0;

    read_stocks(stocks, MAX_STOCKS);
    num_stocks = MAX_STOCKS;

    print_stocks(stocks, num_stocks);

    return 0;
}