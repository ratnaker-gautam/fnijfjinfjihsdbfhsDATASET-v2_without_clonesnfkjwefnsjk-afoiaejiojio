//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_PRICE 100

typedef struct {
    char name[20];
    double price;
} stock_t;

int main() {
    // Create an array of stocks
    stock_t stocks[MAX_STOCKS];

    // Initialize the stocks with random names and prices
    srand(time(NULL));
    for (int i = 0; i < MAX_STOCKS; i++) {
        sprintf(stocks[i].name, "Stock %d", i);
        stocks[i].price = (double)rand() / RAND_MAX * MAX_PRICE;
    }

    // Print the initial stock prices
    printf("Initial stock prices:\n");
    for (int i = 0; i < MAX_STOCKS; i++) {
        printf("%s: %.2f\n", stocks[i].name, stocks[i].price);
    }

    // Simulate the stock market for a day
    for (int i = 0; i < 100; i++) {
        // Update the stock prices based on a random walk
        for (int j = 0; j < MAX_STOCKS; j++) {
            double change = (double)rand() / RAND_MAX * 0.1;
            if (rand() % 2 == 0) {
                stocks[j].price += change;
            } else {
                stocks[j].price -= change;
            }
        }

        // Print the current stock prices
        printf("\nCurrent stock prices:\n");
        for (int j = 0; j < MAX_STOCKS; j++) {
            printf("%s: %.2f\n", stocks[j].name, stocks[j].price);
        }
    }

    return 0;
}