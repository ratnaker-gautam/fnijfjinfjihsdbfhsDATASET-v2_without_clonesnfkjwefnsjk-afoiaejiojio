//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_COMPANIES 100
#define MAX_STOCKS 1000
#define MAX_NAME_LEN 50
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int num_stocks;
} company_t;

typedef struct {
    company_t companies[MAX_COMPANIES];
    int num_companies;
} stock_market_t;

void init_stock_market(stock_market_t *market) {
    market->num_companies = 0;
}

void add_company(stock_market_t *market, const char *name, const char *symbol, double price, int num_stocks) {
    if (market->num_companies >= MAX_COMPANIES) {
        printf("Error: Maximum number of companies reached.\n");
        return;
    }

    company_t *company = &market->companies[market->num_companies];
    strncpy(company->name, name, MAX_NAME_LEN);
    strncpy(company->symbol, symbol, MAX_SYMBOL_LEN);
    company->price = price;
    company->num_stocks = num_stocks;

    market->num_companies++;
}

void print_company(const company_t *company) {
    printf("Name: %s\n", company->name);
    printf("Symbol: %s\n", company->symbol);
    printf("Price: $%.2f\n", company->price);
    printf("Number of stocks: %d\n\n", company->num_stocks);
}

void print_stock_market(const stock_market_t *market) {
    printf("Stock Market\n");
    printf("=============\n");

    for (int i = 0; i < market->num_companies; i++) {
        print_company(&market->companies[i]);
    }
}

int main() {
    stock_market_t market;
    init_stock_market(&market);

    add_company(&market, "Apple Inc.", "AAPL", 150.00, 1000000);
    add_company(&market, "Microsoft Corporation", "MSFT", 250.00, 500000);
    add_company(&market, "Amazon.com Inc.", "AMZN", 3500.00, 200000);

    print_stock_market(&market);

    return 0;
}