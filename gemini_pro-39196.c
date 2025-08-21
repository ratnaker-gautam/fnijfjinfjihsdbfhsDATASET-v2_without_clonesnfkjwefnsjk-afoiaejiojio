//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define TICKER_LEN 6
#define NUM_STOCKS 10
#define HISTORY_LEN 100

typedef struct {
    char ticker[TICKER_LEN + 1];
    double price;
    double history[HISTORY_LEN];
    int history_len;
} Stock;

void print_stock(Stock *stock) {
    printf("%s: %.2f\n", stock->ticker, stock->price);
}

void update_stock(Stock *stock, double new_price) {
    memmove(stock->history + 1, stock->history, (stock->history_len - 1) * sizeof(double));
    stock->history[0] = new_price;
    stock->price = new_price;
    if (stock->history_len < HISTORY_LEN) {
        stock->history_len++;
    }
}

int main() {
    srand(time(NULL));

    Stock stocks[NUM_STOCKS];

    for (int i = 0; i < NUM_STOCKS; i++) {
        for (int j = 0; j < TICKER_LEN; j++) {
            stocks[i].ticker[j] = 'A' + rand() % 26;
        }
        stocks[i].ticker[TICKER_LEN] = '\0';
        stocks[i].price = 100.0 + (rand() % 100);
        stocks[i].history[0] = stocks[i].price;
        stocks[i].history_len = 1;
    }

    for (int i = 0; i < NUM_STOCKS; i++) {
        print_stock(&stocks[i]);
    }

    printf("\n");

    for (int i = 0; i < NUM_STOCKS; i++) {
        double new_price = stocks[i].price * (1.0 + (rand() % 20) / 100.0 - 0.1);
        update_stock(&stocks[i], new_price);
        print_stock(&stocks[i]);
    }

    return 0;
}