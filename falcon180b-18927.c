//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

// Define the structure for a stock
typedef struct {
    char symbol[10];
    double price;
    int quantity;
} Stock;

// Function to initialize a stock
void initStock(Stock* s) {
    strcpy(s->symbol, "");
    s->price = 0;
    s->quantity = 0;
}

// Function to print a stock
void printStock(Stock s) {
    printf("Symbol: %s\n", s.symbol);
    printf("Price: $%.2f\n", s.price);
    printf("Quantity: %d\n", s.quantity);
    printf("\n");
}

// Function to buy a stock
void buyStock(Stock* s, double price, int quantity) {
    s->price = price;
    s->quantity += quantity;
}

// Function to sell a stock
void sellStock(Stock* s, double price, int quantity) {
    s->price = price;
    s->quantity -= quantity;
}

// Function to update the price of a stock
void updateStockPrice(Stock* s, double newPrice) {
    s->price = newPrice;
}

int main() {
    // Initialize stocks
    Stock apple = {"AAPL", 150.00, 100};
    Stock google = {"GOOG", 1200.00, 50};

    // Print initial stock prices
    printf("Initial Stock Prices:\n");
    printStock(apple);
    printStock(google);

    // Buy some stocks
    buyStock(&apple, 152.00, 50);
    buyStock(&google, 1210.00, 25);

    // Print updated stock prices
    printf("\nUpdated Stock Prices:\n");
    printStock(apple);
    printStock(google);

    // Sell some stocks
    sellStock(&apple, 149.00, 25);
    sellStock(&google, 1195.00, 10);

    // Print final stock prices
    printf("\nFinal Stock Prices:\n");
    printStock(apple);
    printStock(google);

    return 0;
}