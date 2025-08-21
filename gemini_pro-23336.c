//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of stocks to track.
#define MAX_STOCKS 10

// Define the structure of a stock.
typedef struct stock {
    char symbol[10];
    double price;
    double change;
} stock_t;

// Declare an array of stocks.
stock_t stocks[MAX_STOCKS];

// Declare the number of stocks being tracked.
int num_stocks = 0;

// Function to add a stock to the list of tracked stocks.
void add_stock(char *symbol, double price, double change) {
    // Check if the list of tracked stocks is full.
    if (num_stocks == MAX_STOCKS) {
        printf("Error: The list of tracked stocks is full.\n");
        return;
    }

    // Copy the stock symbol, price, and change into the array of stocks.
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    stocks[num_stocks].change = change;

    // Increment the number of stocks being tracked.
    num_stocks++;
}

// Function to remove a stock from the list of tracked stocks.
void remove_stock(char *symbol) {
    // Find the index of the stock in the array of stocks.
    int index = -1;
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            index = i;
            break;
        }
    }

    // Check if the stock was found.
    if (index == -1) {
        printf("Error: The stock was not found.\n");
        return;
    }

    // Shift the stocks in the array of stocks down to fill the hole created by removing the stock.
    for (int i = index; i < num_stocks - 1; i++) {
        stocks[i] = stocks[i + 1];
    }

    // Decrement the number of stocks being tracked.
    num_stocks--;
}

// Function to print the list of tracked stocks.
void print_stocks() {
    // Print the header.
    printf("Symbol\tPrice\tChange\n");

    // Print the stocks.
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%.2f\t%.2f\n", stocks[i].symbol, stocks[i].price, stocks[i].change);
    }
}

// Main function.
int main() {
    // Add some stocks to the list of tracked stocks.
    add_stock("AAPL", 123.45, 1.23);
    add_stock("GOOG", 890.12, 3.45);
    add_stock("MSFT", 234.56, 0.98);

    // Print the list of tracked stocks.
    print_stocks();

    // Remove a stock from the list of tracked stocks.
    remove_stock("GOOG");

    // Print the list of tracked stocks again.
    print_stocks();

    return 0;
}