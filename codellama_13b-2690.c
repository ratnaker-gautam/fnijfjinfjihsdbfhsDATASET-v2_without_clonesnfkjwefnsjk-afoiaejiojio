//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TICKERS 10
#define UPDATE_INTERVAL 5 // seconds

typedef struct {
    char ticker[10];
    float price;
} Stock;

void update_stock_prices(Stock *stocks, int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        stocks[i].price += (rand() % 100 - 50) / 100.0;
    }
}

void print_stock_prices(Stock *stocks, int num_stocks) {
    printf("Current Stock Prices:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: %f\n", stocks[i].ticker, stocks[i].price);
    }
}

int main() {
    srand(time(NULL));

    Stock stocks[MAX_TICKERS] = {
        {"AAPL", 100.0},
        {"GOOG", 500.0},
        {"AMZN", 200.0},
        {"FB", 300.0},
        {"NFLX", 1000.0},
        {"MSFT", 50.0},
        {"TSLA", 5000.0},
        {"DIS", 30.0},
        {"ADBE", 100.0},
        {"NVDA", 100.0}
    };

    int num_stocks = sizeof(stocks) / sizeof(Stock);

    while (1) {
        update_stock_prices(stocks, num_stocks);
        print_stock_prices(stocks, num_stocks);
        sleep(UPDATE_INTERVAL);
    }

    return 0;
}