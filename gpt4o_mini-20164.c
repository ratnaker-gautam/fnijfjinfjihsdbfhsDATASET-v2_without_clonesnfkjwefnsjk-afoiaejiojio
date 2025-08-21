//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float price;
    float change;
} Stock;

void displayStocks(Stock stocks[], int count) {
    printf("\nPeaceful Stock Market Tracker\n");
    printf("================================\n");
    printf("| %-20s |   Price   | Change   |\n", "Stock Name");
    printf("================================\n");
    
    for (int i = 0; i < count; ++i) {
        printf("| %-20s | $%-8.2f | %+-5.2f |\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }

    printf("================================\n");
}

void generateRandomStockData(Stock *stock) {
    snprintf(stock->name, NAME_LENGTH, "Stock-%d", rand() % 100);
    stock->price = (rand() % 10000) / 100.0; // Price between 0.00 and 100.00
    stock->change = ((rand() % 200) - 100) / 100.0; // Change between -1.00 and 1.00
}

void updateStockPrices(Stock stocks[], int count) {
    for (int i = 0; i < count; ++i) {
        // Randomly update stock price and change
        float changeValue = ((rand() % 200) - 100) / 100.0; // Change between -1.00 and 1.00
        stocks[i].price += changeValue;
        stocks[i].change = changeValue;
    }
}

void holdThePeace(int duration) {
    time_t startTime = time(NULL);
    while (difftime(time(NULL), startTime) < duration) {
        printf("."); fflush(stdout);
        sleep(1);
    }
    printf("\n\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Stock stocks[MAX_STOCKS];
    int stockCount = 10; // Let's track 10 stocks
    char choice;

    // Generate random stock data
    for (int i = 0; i < stockCount; ++i) {
        generateRandomStockData(&stocks[i]);
    }

    while (1) {
        displayStocks(stocks, stockCount);
        
        printf("Press 'u' to update stock prices, 'q' to quit: ");
        scanf(" %c", &choice);
        
        if (choice == 'u') {
            updateStockPrices(stocks, stockCount);
            holdThePeace(5);  // Hold for 5 seconds to imply activity in the market
        } else if (choice == 'q') {
            printf("Thank you for using the Peaceful Stock Market Tracker!\n");
            break;
        } else {
            printf("Invalid choice! Please try again.\n\n");
        }
    }

    return 0;
}