//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    float price;
    float change;
    float percent_change;
} Stock;

void print_stock(Stock stock) {
    printf("Name: %s\n", stock.name);
    printf("Symbol: %s\n", stock.symbol);
    printf("Price: $%.2f\n", stock.price);
    printf("Change: $%.2f (%.2f%%)\n\n", stock.change, stock.percent_change);
}

int compare_stocks(const void *a, const void *b) {
    Stock stock1 = *(Stock *) a;
    Stock stock2 = *(Stock *) b;

    if (stock1.price > stock2.price) {
        return -1;
    } else if (stock1.price < stock2.price) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));

    Stock stocks[MAX_STOCKS];

    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].symbol[0] = '\0';
        stocks[i].price = rand() % 1000 + 1;
        stocks[i].change = rand() % 50 - 25;
        stocks[i].percent_change = stocks[i].change / stocks[i].price * 100;
    }

    qsort(stocks, MAX_STOCKS, sizeof(Stock), compare_stocks);

    printf("Top 10 Stocks:\n");
    for (int i = 0; i < MAX_STOCKS; i++) {
        print_stock(stocks[i]);
    }

    return 0;
}