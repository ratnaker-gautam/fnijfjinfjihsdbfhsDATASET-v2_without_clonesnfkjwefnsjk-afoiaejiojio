//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char symbol[5];
    char name[50];
    float price;
} Stock;

void track_stock(Stock stock) {
    printf("Ticker symbol: %s\n", stock.symbol);
    printf("Stock name: %s\n", stock.name);
    printf("Current price: $%.2f\n", stock.price);
}

void update_stock(Stock stock) {
    srand(time(NULL));
    stock.price += (float)(rand() % 6) / 100.0;
}

void print_stock_prices(Stock stocks[10]) {
    for (int i = 0; i < 10; i++) {
        track_stock(stocks[i]);
        printf("\n");
    }
}

int main() {
    Stock stocks[10];
    int i;

    for (i = 0; i < 10; i++) {
        stocks[i].symbol[0] = 'A' + i;
        stocks[i].name[0] = 'A' + i;
        stocks[i].price = 100.0;
    }

    printf("Initial stock prices:\n");
    print_stock_prices(stocks);

    for (i = 0; i < 1000; i++) {
        int j;
        for (j = 0; j < 10; j++) {
            update_stock(stocks[j]);
        }
        printf("Updated stock prices:\n");
        print_stock_prices(stocks);
    }

    return 0;
}