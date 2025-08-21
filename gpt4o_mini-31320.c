//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Struct to hold stock information
typedef struct {
    char name[30];
    char symbol[10];
    float price;
    float change;
    float volume;
} Stock;

// Function to initialize a stock
void initStock(Stock *stock, const char *name, const char *symbol, float price, float change, float volume) {
    strncpy(stock->name, name, sizeof(stock->name) - 1);
    strncpy(stock->symbol, symbol, sizeof(stock->symbol) - 1);
    stock->price = price;
    stock->change = change;
    stock->volume = volume;
}

// Function to print stock information
void printStock(Stock stock) {
    printf("Company: %s\n", stock.name);
    printf("Symbol: %s\n", stock.symbol);
    printf("Current Price: $%.2f\n", stock.price);
    printf("Price Change: %.2f%%\n", stock.change);
    printf("Volume: %.0f\n", stock.volume);
    printf("--------------------------\n");
}

// Function to simulate price fluctuations
void simulatePriceChange(Stock *stock) {
    float fluctuation = ((rand() % 200) - 100) / 100.0; // Random float between -1.0 and 1.0
    stock->price += fluctuation;
    stock->change = (fluctuation / (stock->price - fluctuation)) * 100; // Update change in percentage
    stock->volume += rand() % 1000; // Simulate volume fluctuation
}

// Function to display menu and handle user choice
void displayMenu(Stock *stocks, int count) {
    int choice;
    do {
        printf("\n*** Stock Market Tracker ***\n");
        printf("1. View All Stocks\n");
        printf("2. Simulate Daily Changes\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Displaying all stocks:\n");
                for (int i = 0; i < count; i++) {
                    printStock(stocks[i]);
                }
                break;
            case 2:
                printf("Simulating daily changes...\n");
                for (int i = 0; i < count; i++) {
                    simulatePriceChange(&stocks[i]);
                }
                break;
            case 3:
                printf("Exiting Tracker. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 3);
}

int main() {
    // Seed random number generator
    srand(time(0));

    // Create an array of stocks
    Stock stocks[5];

    initStock(&stocks[0], "Tech Innovations", "TECH", 150.00, 0.0, 50000);
    initStock(&stocks[1], "Global Finance", "GFN", 75.25, 0.0, 25000);
    initStock(&stocks[2], "Health Solutions", "HLTH", 60.00, 0.0, 10000);
    initStock(&stocks[3], "Eco Energy", "ECO", 89.50, 0.0, 15000);
    initStock(&stocks[4], "Retail Corp", "RETAIL", 35.75, 0.0, 80000);

    // Display the menu and handle user interaction
    displayMenu(stocks, 5);
    
    return 0;
}