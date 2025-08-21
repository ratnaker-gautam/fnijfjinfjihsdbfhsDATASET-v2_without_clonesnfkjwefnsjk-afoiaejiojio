//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: careful
#include <stdio.h>
#include <string.h>

// Stock struct
typedef struct {
    char name[50];
    float price;
    int quantity;
} Stock;

// Portfolio struct
typedef struct {
    Stock stocks[10];
    int num_stocks;
} Portfolio;

// Function to add a stock to the portfolio
void add_stock(Portfolio *portfolio, const char *stock_name, float stock_price, int quantity) {
    for (int i = 0; i < portfolio->num_stocks; i++) {
        if (strcmp(stock_name, portfolio->stocks[i].name) == 0) {
            portfolio->stocks[i].quantity += quantity;
            return;
        }
    }

    // If the stock is not already in the portfolio, add it
    if (portfolio->num_stocks < 10) {
        strcpy(portfolio->stocks[portfolio->num_stocks].name, stock_name);
        portfolio->stocks[portfolio->num_stocks].price = stock_price;
        portfolio->stocks[portfolio->num_stocks].quantity = quantity;
        portfolio->num_stocks++;
    } else {
        printf("Error: Portfolio is full.\n");
    }
}

// Function to calculate the total value of the portfolio
float portfolio_value(const Portfolio *portfolio) {
    float total = 0.0;

    for (int i = 0; i < portfolio->num_stocks; i++) {
        total += portfolio->stocks[i].quantity * portfolio->stocks[i].price;
    }

    return total;
}

int main() {
    Portfolio portfolio = {{0}};

    // Add some stocks to the portfolio
    add_stock(&portfolio, "Apple", 150.0, 10);
    add_stock(&portfolio, "Microsoft", 200.0, 5);
    add_stock(&portfolio, "Google", 300.0, 3);

    // Print the portfolio
    printf("Portfolio:\n");
    for (int i = 0; i < portfolio.num_stocks; i++) {
        printf("%s: %d shares @ $%.2f = $%.2f\n", portfolio.stocks[i].name, portfolio.stocks[i].quantity, portfolio.stocks[i].price, portfolio.stocks[i].quantity * portfolio.stocks[i].price);
    }

    // Calculate and print the total value of the portfolio
    float total = portfolio_value(&portfolio);
    printf("\nTotal value of portfolio: $%.2f\n", total);

    return 0;
}