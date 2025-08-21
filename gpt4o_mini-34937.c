//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define TICKER_LENGTH 10

typedef struct {
    char ticker[TICKER_LENGTH];
    double price;
    int quantity;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} Portfolio;

void add_stock(Portfolio *portfolio, const char *ticker, double price, int quantity) {
    if (portfolio->count >= MAX_STOCKS) {
        printf("Portfolio is full. Cannot add more stocks.\n");
        return;
    }
    strncpy(portfolio->stocks[portfolio->count].ticker, ticker, TICKER_LENGTH);
    portfolio->stocks[portfolio->count].price = price;
    portfolio->stocks[portfolio->count].quantity = quantity;
    portfolio->count++;
}

void update_stock_price(Portfolio *portfolio, const char *ticker, double new_price) {
    for (int i = 0; i < portfolio->count; i++) {
        if (strcmp(portfolio->stocks[i].ticker, ticker) == 0) {
            portfolio->stocks[i].price = new_price;
            printf("Updated %s stock price to %.2f\n", ticker, new_price);
            return;
        }
    }
    printf("Stock with ticker %s not found.\n", ticker);
}

double calculate_portfolio_value(Portfolio *portfolio) {
    double total_value = 0.0;
    for (int i = 0; i < portfolio->count; i++) {
        total_value += portfolio->stocks[i].price * portfolio->stocks[i].quantity;
    }
    return total_value;
}

void print_portfolio(const Portfolio *portfolio) {
    printf("\nCurrent Portfolio:\n");
    for (int i = 0; i < portfolio->count; i++) {
        printf("Ticker: %s | Quantity: %d | Price: %.2f | Value: %.2f\n", 
                portfolio->stocks[i].ticker,
                portfolio->stocks[i].quantity,
                portfolio->stocks[i].price,
                portfolio->stocks[i].price * portfolio->stocks[i].quantity);
    }
    printf("Total Portfolio Value: %.2f\n", calculate_portfolio_value(portfolio));
}

void generate_random_prices(Portfolio *portfolio) {
    srand(time(NULL));
    for (int i = 0; i < portfolio->count; i++) {
        double random_price = (rand() % 10000) / 100.0; // Generates price between 0.00 to 100.00
        update_stock_price(portfolio, portfolio->stocks[i].ticker, random_price);
    }
}

int main() {
    Portfolio portfolio;
    portfolio.count = 0;

    // Adding some stocks to the portfolio
    add_stock(&portfolio, "AAPL", 145.09, 10);
    add_stock(&portfolio, "GOOGL", 2730.18, 5);
    add_stock(&portfolio, "TSLA", 688.99, 8);
    add_stock(&portfolio, "AMZN", 3342.88, 2);

    print_portfolio(&portfolio);

    // Simulating daily price updates
    for (int day = 1; day <= 5; day++) {
        printf("\nDay %d: Generating new prices...\n", day);
        generate_random_prices(&portfolio);
        print_portfolio(&portfolio);
    }

    return 0;
}