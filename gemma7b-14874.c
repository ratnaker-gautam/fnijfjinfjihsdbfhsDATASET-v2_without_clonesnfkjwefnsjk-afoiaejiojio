//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NUM_STOCK 5

char stock_name[NUM_STOCK][20] = {
    "Apple Inc.",
    "Microsoft Corp.",
    "Amazon Inc.",
    "Tesla Motors Inc.",
    "Netflix Inc."
};

double stock_price[NUM_STOCK] = {
    228.68,
    282.14,
    168.34,
    1008.12,
    168.62
};

void update_stock_price() {
    // Simulate stock price update
    for (int i = 0; i < NUM_STOCK; i++) {
        stock_price[i] = rand() % 100 + 100.0;
    }
}

void display_stock_list() {
    // Print stock name and price
    for (int i = 0; i < NUM_STOCK; i++) {
        printf("%s - $%.2lf\n", stock_name[i], stock_price[i]);
    }
}

int main() {
    // Update stock price
    update_stock_price();

    // Display stock list
    display_stock_list();

    // Sleep for 5 seconds
    sleep(5);

    // Update stock price again
    update_stock_price();

    // Display stock list again
    display_stock_list();

    return 0;
}