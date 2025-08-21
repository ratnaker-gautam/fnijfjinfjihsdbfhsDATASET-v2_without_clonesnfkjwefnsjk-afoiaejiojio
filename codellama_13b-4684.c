//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: genius
// Stock Market Tracker
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100

// Structure to store stock information
typedef struct {
    char name[32];
    float price;
    float change;
} Stock;

// Function to print stock information
void printStock(Stock *stock) {
    printf("%s: $%.2f (%.2f%%)\n", stock->name, stock->price, stock->change);
}

// Function to update stock information
void updateStock(Stock *stock, float newPrice) {
    float change = (newPrice - stock->price) / stock->price;
    stock->price = newPrice;
    stock->change = change;
}

// Function to add a new stock to the list
void addStock(Stock *stocks, int *numStocks, char *name, float price) {
    // Check if the stock list is full
    if (*numStocks == MAX_STOCKS) {
        printf("Stock list is full, unable to add %s.\n", name);
        return;
    }

    // Add the new stock to the list
    strcpy(stocks[*numStocks].name, name);
    stocks[*numStocks].price = price;
    stocks[*numStocks].change = 0.0;
    (*numStocks)++;
}

// Function to remove a stock from the list
void removeStock(Stock *stocks, int *numStocks, char *name) {
    // Check if the stock list is empty
    if (*numStocks == 0) {
        printf("Stock list is empty, unable to remove %s.\n", name);
        return;
    }

    // Find the index of the stock to remove
    int index = -1;
    for (int i = 0; i < *numStocks; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the stock was found, remove it from the list
    if (index != -1) {
        for (int i = index; i < *numStocks - 1; i++) {
            stocks[i] = stocks[i + 1];
        }
        (*numStocks)--;
    } else {
        printf("Stock %s not found in list.\n", name);
    }
}

// Main function
int main() {
    // Initialize the stock list
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    // Add some stocks to the list
    addStock(stocks, &numStocks, "Apple", 120.50);
    addStock(stocks, &numStocks, "Microsoft", 100.25);
    addStock(stocks, &numStocks, "Google", 130.75);

    // Print the stock list
    printf("Stock list: \n");
    for (int i = 0; i < numStocks; i++) {
        printStock(&stocks[i]);
    }

    // Update the price of Google
    updateStock(&stocks[2], 135.00);

    // Print the updated stock list
    printf("\nUpdated stock list: \n");
    for (int i = 0; i < numStocks; i++) {
        printStock(&stocks[i]);
    }

    // Remove Apple from the list
    removeStock(stocks, &numStocks, "Apple");

    // Print the updated stock list
    printf("\nUpdated stock list: \n");
    for (int i = 0; i < numStocks; i++) {
        printStock(&stocks[i]);
    }

    return 0;
}