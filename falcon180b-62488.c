//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10
#define MAX_VOLUME_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int volume;
    time_t timestamp;
} stock_t;

void initialize_stock(stock_t *stock) {
    memset(stock, 0, sizeof(stock_t));
}

void print_stock(const stock_t *stock) {
    printf("%-20s %-10s $%.2f %10d %s\n", stock->name, stock->symbol, stock->price, stock->volume, ctime(&stock->timestamp));
}

int compare_stocks(const void *a, const void *b) {
    const stock_t *stock1 = (const stock_t *)a;
    const stock_t *stock2 = (const stock_t *)b;

    if (stock1->price > stock2->price) {
        return -1;
    } else if (stock1->price < stock2->price) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    stock_t stocks[MAX_STOCKS];
    int num_stocks = 0;

    initialize_stock(&stocks[num_stocks]);
    strcpy(stocks[num_stocks].name, "Apple");
    strcpy(stocks[num_stocks].symbol, "AAPL");
    stocks[num_stocks].price = 150.00;
    stocks[num_stocks].volume = 1000000;
    time(&stocks[num_stocks].timestamp);

    num_stocks++;

    qsort(stocks, num_stocks, sizeof(stock_t), compare_stocks);

    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }

    return 0;
}