//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of stocks to track
#define MAX_STOCKS 10

// Define the structure of a stock
typedef struct {
    char symbol[10];  // Stock symbol (e.g., "AAPL")
    float price;     // Current stock price
    float change;    // Change in stock price since the previous day
} Stock;

// Define the array of stocks to track
Stock stocks[MAX_STOCKS];

// Function to get the current stock price for a given symbol
float get_stock_price(char *symbol) {
    // Simulate getting the stock price from an online source
    if (strcmp(symbol, "AAPL") == 0) {
        return 150.00;
    } else if (strcmp(symbol, "MSFT") == 0) {
        return 200.00;
    } else if (strcmp(symbol, "GOOG") == 0) {
        return 250.00;
    } else {
        return 0.00;  // Return 0.00 for an invalid symbol
    }
}

// Function to update the stock prices and changes
void update_stock_data() {
    // Get the current stock prices and update the prices and changes in the stocks array
    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].price = get_stock_price(stocks[i].symbol);
        stocks[i].change = stocks[i].price - stocks[i].price;
    }
}

// Function to print the stock table
void print_stock_table() {
    // Print the header
    printf("%-10s\t%-10s\t%-10s\n", "Symbol", "Price", "Change");

    // Print the stock data
    for (int i = 0; i < MAX_STOCKS; i++) {
        printf("%-10s\t%-10.2f\t%-10.2f\n", stocks[i].symbol, stocks[i].price, stocks[i].change);
    }
}

// Main function
int main() {
    // Initialize the stocks array
    strcpy(stocks[0].symbol, "AAPL");
    strcpy(stocks[1].symbol, "MSFT");
    strcpy(stocks[2].symbol, "GOOG");

    // Update the stock prices and changes
    update_stock_data();

    // Print the stock table
    print_stock_table();

    return 0;
}