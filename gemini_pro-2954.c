//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of stocks to track
#define MAX_STOCKS 10

// Define the structure of a stock
typedef struct {
    char *name;
    double price;
    double change;
    time_t timestamp;
} stock_t;

// Create an array of stocks
stock_t stocks[MAX_STOCKS];

// Initialize the stock tracker
void init_stock_tracker() {
    // Set the initial price and change for each stock
    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].name = malloc(32);
        sprintf(stocks[i].name, "Stock %d", i + 1);
        stocks[i].price = (double)rand() / RAND_MAX * 100.0;
        stocks[i].change = (double)rand() / RAND_MAX * 10.0 - 5.0;
        stocks[i].timestamp = time(NULL);
    }
}

// Display the stock tracker
void display_stock_tracker() {
    // Print the header
    printf("Stock Tracker\n");
    printf("--------------------\n");
    printf("%-20s%-10s%-10s%-20s\n", "Name", "Price", "Change", "Timestamp");

    // Print the stocks
    for (int i = 0; i < MAX_STOCKS; i++) {
        printf("%-20s%-10.2f%-10.2f%s", stocks[i].name, stocks[i].price, stocks[i].change, ctime(&stocks[i].timestamp));
    }
}

// Update the stock tracker
void update_stock_tracker() {
    // Update the price and change for each stock
    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].price += (double)rand() / RAND_MAX * 10.0 - 5.0;
        stocks[i].change = (stocks[i].price - stocks[i].price) / stocks[i].price * 100.0;
        stocks[i].timestamp = time(NULL);
    }
}

// Main function
int main() {
    // Initialize the stock tracker
    init_stock_tracker();

    // Display the stock tracker
    display_stock_tracker();

    // Update the stock tracker
    update_stock_tracker();

    // Display the stock tracker
    display_stock_tracker();

    return 0;
}