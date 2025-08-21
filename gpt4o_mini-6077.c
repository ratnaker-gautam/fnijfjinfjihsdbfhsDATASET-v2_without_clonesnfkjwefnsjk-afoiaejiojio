//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char symbol[6];
    float currentPrice;
    float priceHistory[10];
    int priceCount;
} Stock;

void initializeStock(Stock *stock, const char *symbol, float initialPrice) {
    strncpy(stock->symbol, symbol, sizeof(stock->symbol) - 1);
    stock->currentPrice = initialPrice;
    stock->priceHistory[0] = initialPrice;
    stock->priceCount = 1;
}

void updateStockPrice(Stock *stock, float newPrice) {
    if (stock->priceCount < 10) {
        stock->priceHistory[stock->priceCount] = newPrice;
        stock->priceCount++;
    } else {
        for (int i = 1; i < 10; i++) {
            stock->priceHistory[i - 1] = stock->priceHistory[i];
        }
        stock->priceHistory[9] = newPrice;
    }
    stock->currentPrice = newPrice;
}

void displayStockInfo(const Stock *stock) {
    printf("Stock: %s\n", stock->symbol);
    printf("Current Price: $%.2f\n", stock->currentPrice);
    printf("Price History: ");
    for (int i = 0; i < stock->priceCount; i++) {
        printf("$%.2f ", stock->priceHistory[i]);
    }
    printf("\n");
}

int main() {
    Stock stocks[5];
    const char *symbols[5] = {"AAPL", "GOOG", "MSFT", "AMZN", "TSLA"};
    float prices[5] = {145.00, 2750.00, 290.00, 3400.00, 750.00};

    for (int i = 0; i < 5; i++) {
        initializeStock(&stocks[i], symbols[i], prices[i]);
    }

    // Simulation of stock price updates
    srand(time(NULL));
    for (int day = 0; day < 7; day++) {
        printf("Day %d Stock Prices Updated:\n", day + 1);
        for (int i = 0; i < 5; i++) {
            float priceFluctuation = ((rand() % 200) - 100) / 100.0;  // Change between -1.00 and +1.00
            float newPrice = stocks[i].currentPrice + priceFluctuation;
            updateStockPrice(&stocks[i], newPrice);
            displayStockInfo(&stocks[i]);
        }
        printf("\n");
        sleep(1);  // Simulate waiting a day
    }

    return 0;
}