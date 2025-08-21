//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 10
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    float price;
    float change;
} Stock;

void populateStocks(Stock stocks[], int count) {
    const char* names[] = {"AAPL", "GOOGL", "TSLA", "AMZN", "MSFT", "FB", "NFLX", "NVDA", "AMD", "BTC"};
    for (int i = 0; i < count; i++) {
        strcpy(stocks[i].name, names[i]);
        stocks[i].price = (rand() % 1000) + ((rand() % 100) / 100.0); // Price between 0 and 1000
        stocks[i].change = ((rand() % 200) - 100) / 10.0; // Change between -10.0 and +10.0
    }
}

void displayStocks(Stock stocks[], int count) {
    printf("\n------ Stock Market Tracker ------\n");
    printf("| %-10s | %-7s | %-7s |\n", "Name", "Price", "Change");
    printf("--------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-10s | $%-6.2f | %-7.2f |\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("--------------------------------------\n\n");
}

void updateStocks(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        float priceFluctuation = ((rand() % 200) - 100) / 100.0;
        stocks[i].price += priceFluctuation;
        stocks[i].change = priceFluctuation; // Last change becomes the new change
    }
}

void sortStocks(Stock stocks[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (stocks[i].change < stocks[j].change) {
                Stock temp = stocks[i];
                stocks[i] = stocks[j];
                stocks[j] = temp;
            }
        }
    }
}

void displayMenu() {
    printf("Welcome to the Stock Market Tracker!\n");
    printf("Please choose an option:\n");
    printf("1. View stocks\n");
    printf("2. Update stocks\n");
    printf("3. Exit\n");
    printf("Select an option (1-3): ");
}

int main() {
    srand(time(0)); // Seed the random number generator
    Stock stocks[MAX_STOCKS];
    int stockCount = 10;

    populateStocks(stocks, stockCount);
    
    int choice = 0;

    while (choice != 3) {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number between 1 and 3.\n");
            // Clear the input buffer
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                displayStocks(stocks, stockCount);
                break;
            case 2:
                updateStocks(stocks, stockCount);
                printf("Stocks updated successfully!\n");
                sortStocks(stocks, stockCount);
                break;
            case 3:
                printf("Thank you for using the Stock Market Tracker! Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please select an option between 1 and 3.\n");
        }
    }

    return 0;
}