//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: interoperable
// Stock market tracker program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Stock structure
struct Stock {
    char name[50];
    float price;
    int quantity;
};

// Stock market structure
struct Market {
    struct Stock stocks[10];
    int num_stocks;
};

// Add stock to market
void add_stock(struct Market* market, char* name, float price, int quantity) {
    struct Stock stock;
    strcpy(stock.name, name);
    stock.price = price;
    stock.quantity = quantity;
    market->stocks[market->num_stocks++] = stock;
}

// Update stock price
void update_stock(struct Market* market, char* name, float new_price) {
    for (int i = 0; i < market->num_stocks; i++) {
        if (strcmp(market->stocks[i].name, name) == 0) {
            market->stocks[i].price = new_price;
            break;
        }
    }
}

// Display market overview
void display_market(struct Market* market) {
    printf("Market Overview\n");
    for (int i = 0; i < market->num_stocks; i++) {
        printf("%s: %f (%d shares)\n", market->stocks[i].name, market->stocks[i].price, market->stocks[i].quantity);
    }
}

int main() {
    // Create market
    struct Market market;
    market.num_stocks = 0;

    // Add stocks
    add_stock(&market, "Apple", 100.00, 1000);
    add_stock(&market, "Microsoft", 50.00, 500);
    add_stock(&market, "Amazon", 20.00, 200);

    // Update stock prices
    update_stock(&market, "Apple", 105.00);
    update_stock(&market, "Microsoft", 55.00);
    update_stock(&market, "Amazon", 25.00);

    // Display market overview
    display_market(&market);

    return 0;
}