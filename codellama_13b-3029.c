//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: peaceful
// Stock market tracker program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

// Structure to hold stock information
struct Stock {
    char name[50];
    float price;
    int quantity;
};

// Function to update the stock information
void update_stock(struct Stock *stock) {
    // Generate random price change
    float price_change = (rand() % 100) / 100.0;

    // Update the price and quantity
    stock->price += price_change;
    stock->quantity += rand() % 100;
}

// Function to print the stock information
void print_stock(struct Stock *stock) {
    printf("%s: %0.2f - %d\n", stock->name, stock->price, stock->quantity);
}

int main() {
    // Create an array of stocks
    struct Stock stocks[5] = {
        {"Apple", 100.0, 1000},
        {"Google", 120.0, 1200},
        {"Facebook", 150.0, 1500},
        {"Amazon", 180.0, 1800},
        {"Microsoft", 200.0, 2000}
    };

    // Loop through the stocks and update their information
    for (int i = 0; i < 5; i++) {
        update_stock(&stocks[i]);
    }

    // Print the stock information
    for (int i = 0; i < 5; i++) {
        print_stock(&stocks[i]);
    }

    return 0;
}