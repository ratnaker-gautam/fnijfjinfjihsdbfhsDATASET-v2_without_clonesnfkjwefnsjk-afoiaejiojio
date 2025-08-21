//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <Windows.h>
#else
#include <unistd.h>
#endif

#define MAX_STOCKS 100

typedef struct {
    char symbol[10];
    double price;
    double change;
} stock_t;

stock_t stocks[MAX_STOCKS];
int num_stocks = 0;

void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void print_stock(stock_t *stock) {
    printf("%s %.2f %+.2f\n", stock->symbol, stock->price, stock->change);
}

void print_stocks() {
    clear_screen();
    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }
}

void update_stocks() {
    // Simulate getting stock prices from a server

    for (int i = 0; i < num_stocks; i++) {
        stocks[i].price += (rand() % 100) / 100.0;
        stocks[i].change = stocks[i].price - stocks[i].price;
    }
}

int main() {
    // Initialize the stock list

    strcpy(stocks[0].symbol, "AAPL");
    stocks[0].price = 100.0;
    stocks[0].change = 0.0;

    strcpy(stocks[1].symbol, "GOOG");
    stocks[1].price = 120.0;
    stocks[1].change = 0.0;

    strcpy(stocks[2].symbol, "MSFT");
    stocks[2].price = 140.0;
    stocks[2].change = 0.0;

    num_stocks = 3;

    // Main loop

    while (1) {
        update_stocks();
        print_stocks();

        // Sleep for 1 second

        sleep(1);
    }

    return 0;
}