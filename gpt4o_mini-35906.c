//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_STOCKS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} Stock;

void displayStockInfo(Stock stocks[], int count) {
    printf("\nStock Market Tracker\n");
    printf("-----------------------------\n");
    printf("| %-15s | %-6s | %-8s |\n", "Stock Name", "Price", "Quantity");
    printf("-----------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("| %-15s | $%.2f | %-8d |\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
    printf("-----------------------------\n");
}

void updateStockPrice(Stock *stock) {
    float change = ((float)(rand() % 100) - 50) / 100; // Simulate price change of -0.50 to +0.49
    stock->price += change;
    
    if (stock->price < 0) {
        stock->price = 0; // Ensure price doesn't go negative
    }
}

void simulateMarket(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        updateStockPrice(&stocks[i]);
    }
}

void buyStock(Stock *portfolio, Stock stock, int *pStockCount) {
    portfolio[*pStockCount] = stock;
    (*pStockCount)++;
}

void displayPortfolio(Stock portfolio[], int count) {
    printf("\nYour Stock Portfolio\n");
    printf("-----------------------------\n");
    printf("| %-15s | %-8s |\n", "Stock Name", "Quantity");
    printf("-----------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("| %-15s | %-8d |\n", portfolio[i].name, portfolio[i].quantity);
    }
    printf("-----------------------------\n");
}

int main() {
    Stock stocks[MAX_STOCKS] = {
        {"Apple", 150.00, 100},
        {"Google", 2800.00, 50},
        {"Tesla", 900.00, 75},
        {"Amazon", 3400.00, 30},
        {"Microsoft", 300.00, 80},
        {"Meta", 220.00, 60},
        {"NVIDIA", 220.00, 40},
        {"Netflix", 620.00, 25},
        {"Paypal", 290.00, 35},
        {"Adobe", 500.00, 20}
    };

    Stock portfolio[MAX_STOCKS];
    int stockCount = 10;
    int portfolioCount = 0;
    
    while (1) {
        displayStockInfo(stocks, stockCount);
        char choice;
        
        printf("Do you want to buy a stock? (y/n): ");
        scanf(" %c", &choice);
        
        if (choice == 'y') {
            char stockName[MAX_NAME_LENGTH];
            int quantity;
            
            printf("Enter the stock name: ");
            scanf("%s", stockName);
            printf("Enter the quantity to buy: ");
            scanf("%d", &quantity);
            
            for (int i = 0; i < stockCount; i++) {
                if (strcmp(stocks[i].name, stockName) == 0) {
                    if (stocks[i].quantity >= quantity) {
                        stocks[i].quantity -= quantity;
                        Stock selectedStock = stocks[i];
                        selectedStock.quantity = quantity; // Set the quantity in portfolio
                        buyStock(portfolio, selectedStock, &portfolioCount);
                        printf("Successfully bought %d shares of %s\n", quantity, stockName);
                    } else {
                        printf("Insufficient quantity available for %s\n", stockName);
                    }
                    break;
                }
            }
        } else if (choice == 'n') {
            printf("Leaving the buying process...\n");
        } else {
            printf("Invalid choice. Please enter 'y' or 'n'.\n");
        }
        
        simulateMarket(stocks, stockCount);
        displayPortfolio(portfolio, portfolioCount);
        
        sleep(2); // Sleep to simulate time between market updates
    }

    return 0;
}