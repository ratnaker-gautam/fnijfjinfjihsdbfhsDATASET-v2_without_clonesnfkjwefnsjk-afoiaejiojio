//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the maximum number of stocks that can be tracked
#define MAX_STOCKS 10

// Define the structure for a stock
typedef struct {
    char name[20]; // Name of the stock
    float price; // Current price of the stock
    int numShares; // Number of shares owned
} Stock;

// Function to initialize a stock
void initStock(Stock* stock, char* name, float price, int numShares) {
    strcpy(stock->name, name);
    stock->price = price;
    stock->numShares = numShares;
}

// Function to display a stock
void displayStock(Stock stock) {
    printf("Name: %s\n", stock.name);
    printf("Price: $%.2f\n", stock.price);
    printf("Number of shares: %d\n", stock.numShares);
}

// Function to update the price of a stock
void updateStockPrice(Stock* stock, float newPrice) {
    stock->price = newPrice;
}

// Function to buy shares of a stock
void buyShares(Stock* stock, int numShares) {
    stock->numShares += numShares;
}

// Function to sell shares of a stock
void sellShares(Stock* stock, int numShares) {
    if (stock->numShares >= numShares) {
        stock->numShares -= numShares;
    } else {
        printf("Not enough shares available to sell.\n");
    }
}

// Function to calculate the total value of all stocks owned
float calculateTotalValue(Stock stocks[], int numStocks) {
    float totalValue = 0.0;
    for (int i = 0; i < numStocks; i++) {
        totalValue += stocks[i].price * stocks[i].numShares;
    }
    return totalValue;
}

int main() {
    // Initialize an array of stocks
    Stock stocks[MAX_STOCKS];
    
    // Initialize the first stock
    initStock(&stocks[0], "Apple", 150.00, 100);
    
    // Initialize the second stock
    initStock(&stocks[1], "Google", 1200.00, 50);
    
    // Display the initial portfolio
    printf("Initial Portfolio:\n");
    for (int i = 0; i < 2; i++) {
        displayStock(stocks[i]);
    }
    
    // Update the price of the first stock
    updateStockPrice(&stocks[0], 160.00);
    
    // Display the updated portfolio
    printf("\nPortfolio after price update:\n");
    for (int i = 0; i < 2; i++) {
        displayStock(stocks[i]);
    }
    
    // Buy more shares of the first stock
    buyShares(&stocks[0], 50);
    
    // Display the updated portfolio
    printf("\nPortfolio after buying more shares:\n");
    for (int i = 0; i < 2; i++) {
        displayStock(stocks[i]);
    }
    
    // Sell some shares of the second stock
    sellShares(&stocks[1], 10);
    
    // Display the updated portfolio
    printf("\nPortfolio after selling shares:\n");
    for (int i = 0; i < 2; i++) {
        displayStock(stocks[i]);
    }
    
    // Calculate the total value of all stocks owned
    float totalValue = calculateTotalValue(stocks, 2);
    
    // Display the total value
    printf("\nTotal value of portfolio: $%.2f\n", totalValue);
    
    return 0;
}