//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_STOCKS 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    float price;
    float change;
} Stock;

void displayStocks(Stock stocks[], int count) {
    printf("\nStock Tracker\n");
    printf("---------------------------------------------------\n");
    printf("| %-15s | %-9s | %-7s |\n", "Stock Name", "Price", "Change");
    printf("---------------------------------------------------\n");
    for(int i = 0; i < count; i++) {
        printf("| %-15s | $%-8.2f | %6.2f%% |\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("---------------------------------------------------\n");
    printf("Press Ctrl+C to exit.\n");
}

void updateStockPrices(Stock stocks[], int count) {
    for(int i = 0; i < count; i++) {
        float random_change = ((float)rand() / RAND_MAX) * 2 - 1; // Change in range of -1 to 1
        stocks[i].price += random_change;
        if (stocks[i].price < 0) {
            stocks[i].price = 0; // Ensure no negative prices
        }
        stocks[i].change = random_change; // Update change
    }
}

void initializeStocks(Stock stocks[], int count) {
    char *names[] = {"Apple", "Google", "Amazon", "Microsoft", "Facebook",
                     "Tesla", "IBM", "Netflix", "NVIDIA", "Adobe"};
    
    for(int i = 0; i < count; i++) {
        strncpy(stocks[i].name, names[i], NAME_LENGTH);
        stocks[i].price = (float)(rand() % 1000) / 10; // Initial price between 0 to 100
        stocks[i].change = 0.0; // Initially no change
    }
}

void clearScreen() {
    // A simple way to clear the screen
    printf("\033[H\033[J");
}

int main() {
    srand(time(NULL));
    Stock stocks[MAX_STOCKS];
    int count = 10; // Total number of stocks

    initializeStocks(stocks, count);

    while(1) {
        clearScreen();
        displayStocks(stocks, count);
        updateStockPrices(stocks, count);
        sleep(2); // Refresh every 2 seconds
    }

    return 0;
}