//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: innovative
// Welcome to the Stock Market Tracker, where you'll be the maestro of your investments!

#include <stdio.h>
#include <stdlib.h>

// Stock data
typedef struct Stock {
    char ticker[10];   // Stock symbol
    float price;      // Current stock price
    float volume;     // Traded volume in the last trading day
} Stock;

// User portfolio
typedef struct Portfolio {
    Stock stocks[10]; // Array to store up to 10 tracked stocks
    int num_stocks;    // Number of stocks in the portfolio
} Portfolio;

// Function declarations
void init_portfolio(Portfolio *portfolio);
void add_stock(Portfolio *portfolio, const char *ticker, float price, float volume);
void remove_stock(Portfolio *portfolio, const char *ticker);
void update_price(Portfolio *portfolio, const char *ticker, float new_price);
void print_portfolio(const Portfolio *portfolio);

int main() {
    // Initialize the portfolio
    Portfolio portfolio;
    init_portfolio(&portfolio);

    // Add some stocks to the portfolio
    add_stock(&portfolio, "APPL", 120.0, 10000);
    add_stock(&portfolio, "GOOG", 140.5, 5000);
    add_stock(&portfolio, "AMZN", 175.8, 3000);

    // Update the price of a stock
    update_price(&portfolio, "APPL", 122.5);

    // Remove a stock from the portfolio
    remove_stock(&portfolio, "GOOG");

    // Print the updated portfolio
    print_portfolio(&portfolio);

    return 0;
}

// Initialize the portfolio with no stocks
void init_portfolio(Portfolio *portfolio) {
    portfolio->num_stocks = 0;
}

// Add a stock to the portfolio
void add_stock(Portfolio *portfolio, const char *ticker, float price, float volume) {
    if (portfolio->num_stocks < 10) {
        portfolio->stocks[portfolio->num_stocks].price = price;
        portfolio->stocks[portfolio->num_stocks].volume = volume;
        strcpy(portfolio->stocks[portfolio->num_stocks].ticker, ticker);
        portfolio->num_stocks++;
    } else {
        printf("Portfolio is full. Cannot add more stocks.\n");
    }
}

// Remove a stock from the portfolio
void remove_stock(Portfolio *portfolio, const char *ticker) {
    int i;
    for (i = 0; i < portfolio->num_stocks; i++) {
        if (strcmp(portfolio->stocks[i].ticker, ticker) == 0) {
            // Shift remaining stocks to fill the gap
            for (int j = i; j < portfolio->num_stocks - 1; j++) {
                portfolio->stocks[j] = portfolio->stocks[j + 1];
            }
            portfolio->num_stocks--;
            break;
        }
    }
}

// Update the price of a stock
void update_price(Portfolio *portfolio, const char *ticker, float new_price) {
    int i;
    for (i = 0; i < portfolio->num_stocks; i++) {
        if (strcmp(portfolio->stocks[i].ticker, ticker) == 0) {
            portfolio->stocks[i].price = new_price;
            break;
        }
    }
}

// Print the portfolio
void print_portfolio(const Portfolio *portfolio) {
    printf("Your portfolio:\n");
    for (int i = 0; i < portfolio->num_stocks; i++) {
        printf("%s: $%.2f (Volume: %.0f)\n",
               portfolio->stocks[i].ticker,
               portfolio->stocks[i].price,
               portfolio->stocks[i].volume);
    }
}