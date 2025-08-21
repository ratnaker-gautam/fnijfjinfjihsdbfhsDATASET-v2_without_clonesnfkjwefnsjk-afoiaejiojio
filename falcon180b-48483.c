//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 10
#define MAX_NAME_LENGTH 20

// Define the structure for each stock
typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
    int quantity;
} Stock;

// Function to initialize a stock with default values
void initStock(Stock *stock) {
    strcpy(stock->name, "N/A");
    stock->price = 0.0;
    stock->quantity = 0;
}

// Function to display the details of a stock
void displayStock(Stock stock) {
    printf("Name: %s\n", stock.name);
    printf("Price: $%.2f\n", stock.price);
    printf("Quantity: %d\n\n", stock.quantity);
}

// Function to buy a stock
void buyStock(Stock *stock, double price, int quantity) {
    if (quantity <= 0 || price <= 0.0) {
        printf("Invalid input.\n");
        return;
    }

    if (stock->quantity + quantity > MAX_STOCKS) {
        printf("Not enough stocks available.\n");
        return;
    }

    stock->price = price;
    stock->quantity += quantity;
}

// Function to sell a stock
void sellStock(Stock *stock, double price, int quantity) {
    if (quantity <= 0 || price <= 0.0) {
        printf("Invalid input.\n");
        return;
    }

    if (stock->quantity < quantity) {
        printf("Not enough stocks available.\n");
        return;
    }

    stock->price = price;
    stock->quantity -= quantity;
}

// Function to update the price of a stock
void updatePrice(Stock *stock, double price) {
    if (price <= 0.0) {
        printf("Invalid input.\n");
        return;
    }

    stock->price = price;
}

int main() {
    Stock stocks[MAX_STOCKS];

    // Initialize all stocks with default values
    for (int i = 0; i < MAX_STOCKS; i++) {
        initStock(&stocks[i]);
    }

    // Example usage
    buyStock(&stocks[0], 10.0, 100);
    sellStock(&stocks[0], 15.0, 50);
    updatePrice(&stocks[0], 20.0);

    displayStock(stocks[0]);

    return 0;
}