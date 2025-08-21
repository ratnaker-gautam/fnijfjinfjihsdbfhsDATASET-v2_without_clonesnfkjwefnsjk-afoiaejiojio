//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define TICKER_SIZE 6

typedef struct {
    char ticker[TICKER_SIZE];
    float price;
    int shares;
} Stock;

void initializeStock(Stock *stock, const char *ticker) {
    strncpy(stock->ticker, ticker, TICKER_SIZE - 1);
    stock->price = rand() % 100 + 1; // Random price between 1 and 100
    stock->shares = 0;
}

void updateStockPrice(Stock *stock) {
    float priceChange = (rand() % 200 - 100) / 100.0; // Random change between -1 and 1
    stock->price += priceChange;
    
    // Ensure the price stays above 0
    if (stock->price < 0) {
        stock->price = 0;
    }
}

void displayStocks(Stock stocks[], int count) {
    printf("\nStock Ticker\tPrice\tShares Owned\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t\t%.2f\t%d\n", stocks[i].ticker, stocks[i].price, stocks[i].shares);
    }
}

void buyStock(Stock *stock, int shares) {
    if (shares > 0) {
        stock->shares += shares;
        printf("Bought %d shares of %s at %.2f each.\n", shares, stock->ticker, stock->price);
    } else {
        printf("Cannot buy a non-positive number of shares.\n");
    }
}

void sellStock(Stock *stock, int shares) {
    if (shares > 0 && shares <= stock->shares) {
        stock->shares -= shares;
        printf("Sold %d shares of %s at %.2f each.\n", shares, stock->ticker, stock->price);
    } else {
        printf("Invalid number of shares to sell.\n");
    }
}

int main() {
    srand(time(NULL));
    
    Stock stocks[MAX_STOCKS];
    int stockCount = 0;
    
    char command[10];
    char ticker[TICKER_SIZE];
    int shares;

    // Initialize some example stocks
    initializeStock(&stocks[stockCount++], "AAPL");
    initializeStock(&stocks[stockCount++], "GOOGL");
    initializeStock(&stocks[stockCount++], "AMZN");
    initializeStock(&stocks[stockCount++], "TSLA");
    
    while (1) {
        printf("\nEnter a command (view, buy, sell, update, exit): ");
        scanf("%s", command);
        
        if (strcmp(command, "view") == 0) {
            displayStocks(stocks, stockCount);
        } else if (strcmp(command, "buy") == 0) {
            printf("Enter stock ticker: ");
            scanf("%s", ticker);
            printf("Enter number of shares to buy: ");
            scanf("%d", &shares);
            
            for (int i = 0; i < stockCount; i++) {
                if (strcmp(stocks[i].ticker, ticker) == 0) {
                    buyStock(&stocks[i], shares);
                    break;
                }
            }
        } else if (strcmp(command, "sell") == 0) {
            printf("Enter stock ticker: ");
            scanf("%s", ticker);
            printf("Enter number of shares to sell: ");
            scanf("%d", &shares);
            
            for (int i = 0; i < stockCount; i++) {
                if (strcmp(stocks[i].ticker, ticker) == 0) {
                    sellStock(&stocks[i], shares);
                    break;
                }
            }
        } else if (strcmp(command, "update") == 0) {
            for (int i = 0; i < stockCount; i++) {
                updateStockPrice(&stocks[i]);
            }
            printf("Stock prices have been updated.\n");
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the stock market tracker.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
    
    return 0;
}