//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a stock
typedef struct {
    char name[50];
    float price;
    int quantity;
} Stock;

// Function to display the current state of the market
void displayMarket(Stock market[], int size) {
    printf("Current Market:\n");
    for (int i = 0; i < size; i++) {
        printf("%s - Price: $%.2f - Quantity: %d\n", market[i].name, market[i].price, market[i].quantity);
    }
}

// Function to buy a stock
void buyStock(Stock market[], int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(market[i].name, name) == 0) {
            printf("Buying %s...\n", name);
            market[i].quantity++;
            break;
        }
    }
}

// Function to sell a stock
void sellStock(Stock market[], int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(market[i].name, name) == 0) {
            printf("Selling %s...\n", name);
            market[i].quantity--;
            break;
        }
    }
}

// Function to update the price of a stock
void updatePrice(Stock market[], int size, char* name, float newPrice) {
    for (int i = 0; i < size; i++) {
        if (strcmp(market[i].name, name) == 0) {
            market[i].price = newPrice;
            printf("Updating price of %s to $%.2f...\n", name, newPrice);
            break;
        }
    }
}

int main() {
    // Initialize the market with some stocks
    Stock market[] = {{"Apple", 150.50, 100}, {"Google", 1100.00, 50}, {"Amazon", 1700.00, 25}};
    int size = sizeof(market) / sizeof(market[0]);

    // Display the initial state of the market
    displayMarket(market, size);

    // Perform some trades
    buyStock(market, size, "Apple");
    sellStock(market, size, "Google");
    updatePrice(market, size, "Amazon", 1800.00);

    // Display the final state of the market
    displayMarket(market, size);

    return 0;
}