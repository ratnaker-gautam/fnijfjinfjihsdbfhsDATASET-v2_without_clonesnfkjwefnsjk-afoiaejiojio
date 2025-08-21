//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    float change;
} Stock;

Stock stockList[MAX_STOCKS];
int stockCount = 0;

void addStock(const char *name, float price) {
    if (stockCount < MAX_STOCKS) {
        strcpy(stockList[stockCount].name, name);
        stockList[stockCount].price = price;
        stockList[stockCount].change = 0; // Initial change is 0
        stockCount++;
    } else {
        printf("Stock list is full!\n");
    }
}

void updateStockPrice(const char *name, float newPrice) {
    for (int i = 0; i < stockCount; i++) {
        if (strcmp(stockList[i].name, name) == 0) {
            stockList[i].change = newPrice - stockList[i].price;
            stockList[i].price = newPrice;
            return;
        }
    }
    printf("Stock with name %s not found!\n", name);
}

void displayStocks() {
    printf("\nStock Market Tracker\n");
    printf("----------------------------------------------------\n");
    printf("%-20s %-10s %-10s\n", "Stock Name", "Price", "Change");
    printf("----------------------------------------------------\n");
    
    for (int i = 0; i < stockCount; i++) {
        printf("%-20s $%-9.2f $%-9.2f\n", stockList[i].name, stockList[i].price, stockList[i].change);
    }
    printf("----------------------------------------------------\n");
}

void randomStockUpdates() {
    for (int i = 0; i < stockCount; i++) {
        float randomChange = ((rand() % 2001) - 1000) / 100.0; // Random change between -10.00 and +10.00
        float newPrice = stockList[i].price + randomChange;
        if (newPrice >= 0) {
            updateStockPrice(stockList[i].name, newPrice);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    addStock("Apple", 135.67);
    addStock("Tesla", 880.57);
    addStock("Amazon", 3421.57);
    addStock("Google", 2800.21);
    addStock("Microsoft", 299.35);
    
    int choice;
    while (1) {
        printf("\n1. Display Stocks\n");
        printf("2. Update Stock Price\n");
        printf("3. Simulate Random Stock Updates\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayStocks();
                break;
            case 2: {
                char stockName[MAX_NAME_LENGTH];
                float newPrice;
                printf("Enter stock name: ");
                scanf("%s", stockName);
                printf("Enter new price: ");
                scanf("%f", &newPrice);
                updateStockPrice(stockName, newPrice);
                break;
            }
            case 3:
                randomStockUpdates();
                printf("Random stock updates simulated.\n");
                break;
            case 4:
                printf("Exiting the Stock Market Tracker. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}