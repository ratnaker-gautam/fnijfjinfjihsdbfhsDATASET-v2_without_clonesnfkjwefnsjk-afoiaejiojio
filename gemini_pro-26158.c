//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 30
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char price[MAX_PRICE_LEN];
} Stock;

Stock stocks[MAX_STOCKS];
int num_stocks = 0;

void add_stock(char *name, char *price) {
    if (num_stocks >= MAX_STOCKS) {
        fprintf(stderr, "Error: Too many stocks\n");
        return;
    }

    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].price, price);
    num_stocks++;
}

void print_stocks() {
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: %s\n", stocks[i].name, stocks[i].price);
    }
}

void update_prices() {
    for (int i = 0; i < num_stocks; i++) {
        // Simulate a random price change
        int change = rand() % 10;
        if (rand() % 2 == 0) {
            // Increase price
            sprintf(stocks[i].price, "%.2f", atof(stocks[i].price) + change);
        } else {
            // Decrease price
            sprintf(stocks[i].price, "%.2f", atof(stocks[i].price) - change);
        }
    }
}

int main() {
    srand(time(NULL));

    // Add some initial stocks
    add_stock("AAPL", "100.00");
    add_stock("GOOG", "900.00");
    add_stock("AMZN", "1200.00");

    // Print the initial stock prices
    print_stocks();

    // Update the stock prices every second
    while (1) {
        sleep(1);
        update_prices();
        print_stocks();
    }

    return 0;
}