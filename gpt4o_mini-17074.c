//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} Stock;

void displayStocks(Stock stocks[], int count) {
    printf("\nCurrent Stock Prices:\n");
    printf("---------------------\n");
    printf("%-20s %-10s %-10s\n", "Stock Name", "Price", "Quantity");
    printf("---------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s $%-9.2f %-10d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
    printf("---------------------\n");
}

void updateStockPrice(Stock *stock) {
    // Simulate price change
    float change = ((rand() % 20) - 10) / 100.0; // Change between -10% and +10%
    stock->price += stock->price * change;
    if (stock->price < 0) stock->price = 0; // Ensure price can't be negative
}

void buyStock(Stock *stock, int quantity) {
    stock->quantity += quantity;
    printf("Bought %d shares of %s!\n", quantity, stock->name);
}

void sellStock(Stock *stock, int quantity) {
    if (stock->quantity >= quantity) {
        stock->quantity -= quantity;
        printf("Sold %d shares of %s!\n", quantity, stock->name);
    } else {
        printf("Insufficient shares of %s to sell!\n", stock->name);
    }
}

int main() {
    srand(time(0)); // Seed for random number generation
    Stock stocks[MAX_STOCKS] = {
        {"Apple", 150.75, 10},
        {"Google", 2700.60, 5},
        {"Amazon", 3400.00, 8},
        {"Netflix", 650.00, 15},
        {"Tesla", 750.50, 6}
    };
    
    int stockCount = 5;
    char command[10];
    int stockIndex, quantity;

    printf("Welcome to the Stock Market Tracker!\n");
    
    while (1) {
        displayStocks(stocks, stockCount);
        
        printf("Enter a command (buy/sell/update/exit): ");
        scanf("%s", command);

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the Stock Market Tracker. Happy trading!\n");
            break;
        } else if (strcmp(command, "update") == 0) {
            for (int i = 0; i < stockCount; i++) {
                updateStockPrice(&stocks[i]);
            }
            printf("Stock prices updated!\n");
        } else if (strcmp(command, "buy") == 0) {
            printf("Enter stock index to buy (0-%d): ", stockCount - 1);
            scanf("%d", &stockIndex);
            printf("Enter quantity: ");
            scanf("%d", &quantity);
            if (stockIndex >= 0 && stockIndex < stockCount) {
                buyStock(&stocks[stockIndex], quantity);
            } else {
                printf("Invalid stock index!\n");
            }
        } else if (strcmp(command, "sell") == 0) {
            printf("Enter stock index to sell (0-%d): ", stockCount - 1);
            scanf("%d", &stockIndex);
            printf("Enter quantity: ");
            scanf("%d", &quantity);
            if (stockIndex >= 0 && stockIndex < stockCount) {
                sellStock(&stocks[stockIndex], quantity);
            } else {
                printf("Invalid stock index!\n");
            }
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}