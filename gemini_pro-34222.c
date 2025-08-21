//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_HISTORY 1000

// Structure to represent a stock
struct stock {
    char symbol[10];
    double price;
    double history[MAX_HISTORY];
    int history_count;
};

// Array of stocks
struct stock stocks[MAX_STOCKS];

// Current number of stocks in the array
int stock_count = 0;

// Function to add a stock to the array
void add_stock(char *symbol, double price) {
    // Check if the array is full
    if (stock_count >= MAX_STOCKS) {
        printf("Error: Array is full.\n");
        return;
    }

    // Copy the symbol and price into the array
    strcpy(stocks[stock_count].symbol, symbol);
    stocks[stock_count].price = price;

    // Initialize the history array
    stocks[stock_count].history_count = 0;
    for (int i = 0; i < MAX_HISTORY; i++) {
        stocks[stock_count].history[i] = 0.0;
    }

    // Increment the stock count
    stock_count++;
}

// Function to get the price of a stock
double get_price(char *symbol) {
    // Find the stock in the array
    for (int i = 0; i < stock_count; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            return stocks[i].price;
        }
    }

    // Stock not found
    return -1.0;
}

// Function to update the price of a stock
void update_price(char *symbol, double price) {
    // Find the stock in the array
    for (int i = 0; i < stock_count; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            // Update the price
            stocks[i].price = price;

            // Add the price to the history array
            stocks[i].history[stocks[i].history_count] = price;
            stocks[i].history_count++;

            // If the history array is full, shift the elements down
            if (stocks[i].history_count >= MAX_HISTORY) {
                for (int j = 0; j < MAX_HISTORY - 1; j++) {
                    stocks[i].history[j] = stocks[i].history[j + 1];
                }
                stocks[i].history_count--;
            }

            return;
        }
    }

    // Stock not found
    printf("Error: Stock not found.\n");
}

// Function to print the stock information
void print_stock(char *symbol) {
    // Find the stock in the array
    for (int i = 0; i < stock_count; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            // Print the stock information
            printf("Symbol: %s\n", stocks[i].symbol);
            printf("Price: %.2f\n", stocks[i].price);
            printf("History:\n");
            for (int j = 0; j < stocks[i].history_count; j++) {
                printf("  %.2f\n", stocks[i].history[j]);
            }
            return;
        }
    }

    // Stock not found
    printf("Error: Stock not found.\n");
}

// Main function
int main() {
    // Add some stocks to the array
    add_stock("AAPL", 100.00);
    add_stock("GOOG", 500.00);
    add_stock("MSFT", 200.00);

    // Update the price of some stocks
    update_price("AAPL", 101.00);
    update_price("GOOG", 505.00);

    // Print the stock information
    print_stock("AAPL");
    print_stock("GOOG");
    print_stock("MSFT");

    return 0;
}