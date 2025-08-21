//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a stock structure
typedef struct stock {
    char symbol[10];
    double price;
    double volume;
    int open;
} Stock;

// Function to print stock information
void printStock(Stock stock) {
    printf("Symbol: %s\n", stock.symbol);
    printf("Price: %.2f\n", stock.price);
    printf("Volume: %d\n", stock.volume);
    printf("Open: %d\n", stock.open);
}

// Function to update stock price
void updateStockPrice(Stock *stock, double price) {
    stock->price = price;
}

// Function to update stock volume
void updateStockVolume(Stock *stock, int volume) {
    stock->volume = volume;
}

// Function to update stock open status
void updateStockOpen(Stock *stock, int open) {
    stock->open = open;
}

int main() {
    // Create a stock object
    Stock apple;
    strcpy(apple.symbol, "AAPL");
    apple.price = 150.00;
    apple.volume = 1000;
    apple.open = 1;

    // Print stock information
    printStock(apple);

    // Update stock price
    double newPrice = 152.50;
    updateStockPrice(&apple, newPrice);

    // Print updated stock information
    printStock(apple);

    // Update stock volume
    int newVolume = 2000;
    updateStockVolume(&apple, newVolume);

    // Print updated stock information
    printStock(apple);

    // Update stock open status
    int newOpen = 0;
    updateStockOpen(&apple, newOpen);

    // Print updated stock information
    printStock(apple);

    return 0;
}