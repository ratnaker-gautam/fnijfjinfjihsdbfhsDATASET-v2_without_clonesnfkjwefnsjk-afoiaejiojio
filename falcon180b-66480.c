//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define stock market data structure
typedef struct {
    char symbol[10];
    float price;
    int quantity;
    time_t timestamp;
} Stock;

// Function prototypes
void print_stock(Stock s);
void buy_stock(Stock* s, float price, int quantity);
void sell_stock(Stock* s, float price, int quantity);

int main() {
    // Initialize stocks
    Stock apple = {"AAPL", 100.0, 1000, time(NULL)};
    Stock google = {"GOOG", 500.0, 500, time(NULL)};
    Stock amazon = {"AMZN", 2000.0, 200, time(NULL)};

    // Print initial stock prices
    printf("Initial Stock Prices:\n");
    print_stock(apple);
    print_stock(google);
    print_stock(amazon);

    // Buy and sell stocks
    buy_stock(&apple, 110.0, 200);
    sell_stock(&google, 490.0, 100);

    // Print updated stock prices
    printf("\nUpdated Stock Prices:\n");
    print_stock(apple);
    print_stock(google);
    print_stock(amazon);

    return 0;
}

// Print stock data
void print_stock(Stock s) {
    printf("Symbol: %s\nPrice: $%.2f\nQuantity: %d\nTimestamp: %s",
        s.symbol, s.price, s.quantity, ctime(&s.timestamp));
}

// Buy stock
void buy_stock(Stock* s, float price, int quantity) {
    s->price = price;
    s->quantity += quantity;
    s->timestamp = time(NULL);
}

// Sell stock
void sell_stock(Stock* s, float price, int quantity) {
    s->price = price;
    s->quantity -= quantity;
    s->timestamp = time(NULL);
}