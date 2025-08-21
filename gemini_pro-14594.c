//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a stock
typedef struct Stock {
    char *name;
    double price;
    double change;
} Stock;

// Function to compare two stocks by price
int compareStocksByPrice(const void *a, const void *b) {
    Stock *stock1 = (Stock *)a;
    Stock *stock2 = (Stock *)b;

    if (stock1->price < stock2->price) {
        return -1;
    } else if (stock1->price > stock2->price) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print a stock
void printStock(Stock *stock) {
    printf("%s: $%.2f (%.2f%%)\n", stock->name, stock->price, stock->change);
}

// Main function
int main() {
    // Create an array of stocks
    Stock stocks[] = {
        {"Apple", 123.45, 1.23},
        {"Google", 987.65, -2.34},
        {"Microsoft", 234.56, 0.56},
        {"Amazon", 1987.65, 3.45},
        {"Tesla", 654.32, -1.23},
    };

    // Get the number of stocks
    int numStocks = sizeof(stocks) / sizeof(Stock);

    // Sort the stocks by price
    qsort(stocks, numStocks, sizeof(Stock), compareStocksByPrice);

    // Print the sorted stocks
    for (int i = 0; i < numStocks; i++) {
        printStock(&stocks[i]);
    }

    return 0;
}