//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 30
#define MAX_TICKER_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char ticker[MAX_TICKER_LENGTH];
    float price;
    float change;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} StockPortfolio;

void initializePortfolio(StockPortfolio *portfolio) {
    portfolio->count = 0;
}

void addStock(StockPortfolio *portfolio, const char *name, const char *ticker, float price, float change) {
    if (portfolio->count < MAX_STOCKS) {
        strncpy(portfolio->stocks[portfolio->count].name, name, MAX_NAME_LENGTH - 1);
        strncpy(portfolio->stocks[portfolio->count].ticker, ticker, MAX_TICKER_LENGTH - 1);
        portfolio->stocks[portfolio->count].price = price;
        portfolio->stocks[portfolio->count].change = change;
        portfolio->count++;
    } else {
        printf("Portfolio is full. Cannot add more stocks.\n");
    }
}

void displayStocks(const StockPortfolio *portfolio) {
    if (portfolio->count == 0) {
        printf("No stocks to display.\n");
        return;
    }

    printf("\nStocks in your portfolio:\n");
    printf("%-20s %-10s %-10s %-10s\n", "Name", "Ticker", "Price", "Change");
    for (int i = 0; i < portfolio->count; i++) {
        printf("%-20s %-10s %-10.2f %-10.2f\n",
               portfolio->stocks[i].name,
               portfolio->stocks[i].ticker,
               portfolio->stocks[i].price,
               portfolio->stocks[i].change);
    }
}

void updateStockPrice(StockPortfolio *portfolio, const char *ticker, float newPrice) {
    for (int i = 0; i < portfolio->count; i++) {
        if (strcmp(portfolio->stocks[i].ticker, ticker) == 0) {
            portfolio->stocks[i].change = newPrice - portfolio->stocks[i].price;
            portfolio->stocks[i].price = newPrice;
            printf("Updated stock %s to new price: %.2f\n", ticker, newPrice);
            return;
        }
    }
    printf("Stock with ticker %s not found.\n", ticker);
}

void savePortfolioToFile(const StockPortfolio *portfolio, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Unable to open file");
        return;
    }

    for (int i = 0; i < portfolio->count; i++) {
        fprintf(file, "%s,%s,%.2f,%.2f\n",
                portfolio->stocks[i].name,
                portfolio->stocks[i].ticker,
                portfolio->stocks[i].price,
                portfolio->stocks[i].change);
    }
    fclose(file);
    printf("Portfolio saved to %s\n", filename);
}

void loadPortfolioFromFile(StockPortfolio *portfolio, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file");
        return;
    }

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        char name[MAX_NAME_LENGTH];
        char ticker[MAX_TICKER_LENGTH];
        float price, change;

        sscanf(buffer, "%[^,],%[^,],%f,%f", name, ticker, &price, &change);
        addStock(portfolio, name, ticker, price, change);
    }
    fclose(file);
    printf("Portfolio loaded from %s\n", filename);
}

int main() {
    StockPortfolio myPortfolio;
    initializePortfolio(&myPortfolio);

    addStock(&myPortfolio, "Apple Inc.", "AAPL", 150.10, 0.0);
    addStock(&myPortfolio, "Tesla Inc.", "TSLA", 800.23, 0.0);
    addStock(&myPortfolio, "Amazon.com Inc.", "AMZN", 3400.12, 0.0);

    displayStocks(&myPortfolio);

    updateStockPrice(&myPortfolio, "AAPL", 155.00);
    displayStocks(&myPortfolio);

    savePortfolioToFile(&myPortfolio, "portfolio.csv");
    initializePortfolio(&myPortfolio); // Clear for loading
    loadPortfolioFromFile(&myPortfolio, "portfolio.csv");
    displayStocks(&myPortfolio);

    return 0;
}