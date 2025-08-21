//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a stock
typedef struct {
    char symbol[10];
    char companyName[50];
    float currentPrice;
    float previousPrice;
    float priceChange;
} Stock;

// Function declarations
void initializeStock(Stock* stock, const char* symbol, const char* name, float price);
void updatePrice(Stock* stock, float newPrice);
void displayStockInfo(const Stock* stock);
void displayAllStocks(Stock* stocks, int count);
void calculatePriceChange(Stock* stock);
void sortStocksByPriceChange(Stock* stocks, int count);

int main() {
    const int MAX_STOCKS = 10;
    Stock stocks[MAX_STOCKS];
    int stockCount = 0;
    char command[10];

    // Initialize stocks
    initializeStock(&stocks[stockCount++], "AAPL", "Apple Inc.", 150.00);
    initializeStock(&stocks[stockCount++], "GOOGL", "Alphabet Inc.", 2800.00);
    initializeStock(&stocks[stockCount++], "AMZN", "Amazon.com Inc.", 3400.00);
    initializeStock(&stocks[stockCount++], "TSLA", "Tesla Inc.", 700.00);
    
    while (1) {
        printf("\nStock Market Tracker\n");
        printf("Type 'info' to view stocks, 'update' to update price, 'sort' to sort by price change, 'exit' to quit: ");
        scanf("%s", command);

        if (strcmp(command, "info") == 0) {
            displayAllStocks(stocks, stockCount);
        } else if (strcmp(command, "update") == 0) {
            char symbol[10];
            float newPrice;
            printf("Enter stock symbol: ");
            scanf("%s", symbol);
            printf("Enter new price: ");
            scanf("%f", &newPrice);

            for (int i = 0; i < stockCount; i++) {
                if (strcmp(stocks[i].symbol, symbol) == 0) {
                    updatePrice(&stocks[i], newPrice);
                    printf("Price updated for %s\n", stocks[i].companyName);
                    break;
                }
            }
        } else if (strcmp(command, "sort") == 0) {
            sortStocksByPriceChange(stocks, stockCount);
            printf("Stocks sorted by price change.\n");
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}

void initializeStock(Stock* stock, const char* symbol, const char* name, float price) {
    strcpy(stock->symbol, symbol);
    strcpy(stock->companyName, name);
    stock->currentPrice = price;
    stock->previousPrice = price; // Initially, previous price is the same as current price
    stock->priceChange = 0.0f;
}

void updatePrice(Stock* stock, float newPrice) {
    stock->previousPrice = stock->currentPrice;
    stock->currentPrice = newPrice;
    calculatePriceChange(stock);
}

void displayStockInfo(const Stock* stock) {
    printf("Symbol: %s | Company: %s | Current Price: %.2f | Change: %.2f%%\n", 
           stock->symbol, stock->companyName, stock->currentPrice, stock->priceChange);
}

void displayAllStocks(Stock* stocks, int count) {
    printf("\nCurrent Stocks Information:\n");
    for (int i = 0; i < count; i++) {
        displayStockInfo(&stocks[i]);
    }
}

void calculatePriceChange(Stock* stock) {
    if (stock->previousPrice != 0) {
        stock->priceChange = ((stock->currentPrice - stock->previousPrice) / stock->previousPrice) * 100;
    }
}

void sortStocksByPriceChange(Stock* stocks, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (stocks[j].priceChange < stocks[j + 1].priceChange) {
                Stock temp = stocks[j];
                stocks[j] = stocks[j + 1];
                stocks[j + 1] = temp;
            }
        }
    }
}