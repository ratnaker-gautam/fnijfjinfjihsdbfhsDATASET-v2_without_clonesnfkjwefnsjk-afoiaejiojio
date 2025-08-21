//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    float price;
    float change;
} Stock;

void initializeStocks(Stock stocks[], int numStocks) {
    static const char *stockNames[] = {
        "ABC Corp", "XYZ Inc", "123 Industries", "Tech Innovations", "HealthPlus",
        "FinServ Solutions", "GreenEnergy", "AutoMakers", "RetailGiant", "FoodPro"
    };

    srand(time(NULL));
    
    for (int i = 0; i < numStocks; i++) {
        strcpy(stocks[i].name, stockNames[i % 10]);
        stocks[i].price = (float)(rand() % 10000) / 100; // Price between $0.00 and $99.99
        stocks[i].change = (float)((rand() % 200) - 100) / 100; // Change between -1.00 and +1.00
    }
}

void displayStocks(Stock stocks[], int numStocks) {
    printf("\nCurrent Stock Prices:\n");
    printf("----------------------------------------------\n");
    printf("%-20s %-10s %-10s\n", "Stock Name", "Price ($)", "Change ($)");
    printf("----------------------------------------------\n");
    
    for (int i = 0; i < numStocks; i++) {
        printf("%-20s %-10.2f %-10.2f\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("----------------------------------------------\n");
}

void updateStockPrices(Stock stocks[], int numStocks) {
    for (int i = 0; i < numStocks; i++) {
        float randomFactor = (float)(rand() % 200 - 100) / 100; // Simulate price change
        stocks[i].price += randomFactor;

        // Ensure price doesn't go below zero
        if (stocks[i].price < 0) {
            stocks[i].price = 0;
        }

        // Update the change
        stocks[i].change = randomFactor;
    }
}

void addStock(Stock stocks[], int *numStocks) {
    if (*numStocks >= MAX_STOCKS) {
        printf("Cannot add more stocks. Maximum limit reached!\n");
        return;
    }

    Stock newStock;
    printf("Enter stock name: ");
    scanf("%s", newStock.name);
    newStock.price = (float)(rand() % 10000) / 100; // Initialize to a random price
    newStock.change = 0; // Initial change is zero

    stocks[*numStocks] = newStock;
    (*numStocks)++;
    printf("Stock added successfully!\n");
}

void removeStock(Stock stocks[], int *numStocks) {
    char stockName[NAME_LENGTH];
    printf("Enter stock name to remove: ");
    scanf("%s", stockName);

    for (int i = 0; i < *numStocks; i++) {
        if (strcmp(stocks[i].name, stockName) == 0) {
            for (int j = i; j < *numStocks - 1; j++) {
                stocks[j] = stocks[j + 1];
            }
            (*numStocks)--;
            printf("Stock %s removed successfully!\n", stockName);
            return;
        }
    }
    printf("Stock %s not found!\n", stockName);
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 10; // Start with 10 stocks
    initializeStocks(stocks, numStocks);
    
    int choice;
    
    do {
        printf("\nStock Market Tracker Menu:\n");
        printf("1. Display Stocks\n");
        printf("2. Update Stock Prices\n");
        printf("3. Add Stock\n");
        printf("4. Remove Stock\n");
        printf("5. Exit\n");
        
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayStocks(stocks, numStocks);
                break;
            case 2:
                updateStockPrices(stocks, numStocks);
                printf("Stock prices updated successfully!\n");
                break;
            case 3:
                addStock(stocks, &numStocks);
                break;
            case 4:
                removeStock(stocks, &numStocks);
                break;
            case 5:
                printf("Exiting... Thank you for using the Stock Market Tracker!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);
    
    return 0;
}