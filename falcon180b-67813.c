//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_SYMBOLS 10

typedef struct {
    char symbol[MAX_SYMBOLS];
    double price;
} Stock;

Stock stocks[MAX_STOCKS];

int num_stocks = 0;

void add_stock(char* symbol, double price) {
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    num_stocks++;
}

void print_stocks() {
    printf("Symbol\tPrice\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%.2f\n", stocks[i].symbol, stocks[i].price);
    }
}

void sort_stocks(int (*compare)(const void *, const void *)) {
    qsort(stocks, num_stocks, sizeof(Stock), compare);
}

int compare_price(const void *a, const void *b) {
    double price_a = ((Stock*)a)->price;
    double price_b = ((Stock*)b)->price;

    if (price_a > price_b) {
        return -1;
    } else if (price_a < price_b) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    add_stock("AAPL", 150.00);
    add_stock("GOOG", 1200.00);
    add_stock("MSFT", 100.00);
    add_stock("AMZN", 1800.00);
    add_stock("FB", 200.00);

    print_stocks();

    sort_stocks(compare_price);

    printf("\nSorted by price:\n");
    print_stocks();

    return 0;
}