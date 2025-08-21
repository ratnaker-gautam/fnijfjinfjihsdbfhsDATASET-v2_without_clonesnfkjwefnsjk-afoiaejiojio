//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: creative
/*
 * Stock Market Tracker
 * A creative program that tracks stock prices in the C language
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to represent a stock
typedef struct {
    char name[20];
    double price;
} Stock;

// Function to calculate the total value of a stock portfolio
double calculate_portfolio_value(Stock* stocks, int num_stocks) {
    double total_value = 0;
    for (int i = 0; i < num_stocks; i++) {
        total_value += stocks[i].price;
    }
    return total_value;
}

// Function to print a stock portfolio
void print_portfolio(Stock* stocks, int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f\n", stocks[i].name, stocks[i].price);
    }
}

// Main function
int main() {
    // Declare an array of stocks
    Stock stocks[] = {
        {"Apple", 100},
        {"Google", 50},
        {"Microsoft", 200},
        {"Amazon", 300},
        {"Facebook", 500}
    };

    // Print the initial portfolio value
    printf("Initial portfolio value: $%.2f\n", calculate_portfolio_value(stocks, 5));

    // Update the price of one of the stocks
    stocks[0].price = 150;

    // Print the updated portfolio value
    printf("Updated portfolio value: $%.2f\n", calculate_portfolio_value(stocks, 5));

    // Print the updated portfolio
    print_portfolio(stocks, 5);

    return 0;
}