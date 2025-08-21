//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define MAX_STOCKS 10
#define MAX_DAYS 100

// Define the structure of a stock
typedef struct {
    char symbol[10];
    double price;
    int volume;
} stock_t;

// Function to print the current state of the stock market
void print_market(stock_t stocks[], int num_stocks, int day) {
    printf("\nDay %d:\n", day);
    for (int i = 0; i < num_stocks; i++) {
        printf("Stock %s: $%.2f (volume: %d)\n", stocks[i].symbol, stocks[i].price, stocks[i].volume);
    }
}

// Function to initialize the stock market with random data
void init_market(stock_t stocks[], int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        stocks[i].symbol[0] = 'A' + i; // Use A, B, C, etc. as symbols
        stocks[i].price = rand() % 1000; // Random price between 0 and 999
        stocks[i].volume = rand() % 100000; // Random volume between 0 and 99999
    }
}

// Function to simulate a day in the stock market
void simulate_day(stock_t stocks[], int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        stocks[i].price += rand() % 20 - 10; // Random price change between -10 and 10
        stocks[i].volume += rand() % 1000; // Random volume change between 0 and 999
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    stock_t stocks[MAX_STOCKS];
    int num_stocks = rand() % MAX_STOCKS + 1; // Random number of stocks between 1 and 10

    // Initialize the stock market with random data
    init_market(stocks, num_stocks);

    // Simulate the stock market for 100 days
    for (int day = 1; day <= MAX_DAYS; day++) {
        simulate_day(stocks, num_stocks);

        // Print the current state of the stock market every 10 days
        if (day % 10 == 0) {
            print_market(stocks, num_stocks, day);
        }
    }

    return 0;
}