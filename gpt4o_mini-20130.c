//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

// Define maximum stock companies
#define MAX_COMPANIES 10
#define MAX_NAME_LENGTH 30

// Structure to hold stock information
typedef struct {
    char name[MAX_NAME_LENGTH];
    float currentPrice;
    float change;
} Stock;

// Function prototypes
void initializeStocks(Stock stocks[], int count);
void displayStocks(const Stock stocks[], int count);
void updateStockPrices(Stock stocks[], int count);
void displayMenu();
void handleUserChoice(int choice, Stock stocks[], int count);

int main() {
    Stock stocks[MAX_COMPANIES];
    int numCompanies = 5; // Changeable to represent the number of companies
    initializeStocks(stocks, numCompanies);
    
    int userChoice;
    
    while(1) {
        displayStocks(stocks, numCompanies);
        displayMenu();
        
        printf("Enter your choice (0 to exit): ");
        scanf("%d", &userChoice);
        
        if (userChoice == 0) {
            printf("Exiting Stock Market Tracker. Thank you for using our service!\n");
            break;
        }
        
        handleUserChoice(userChoice, stocks, numCompanies);
    }
    
    return 0;
}

// Initialize stock data
void initializeStocks(Stock stocks[], int count) {
    // Example stock initialization
    strcpy(stocks[0].name, "Futuristic Tech Corp");
    stocks[0].currentPrice = 100.50;
    stocks[0].change = 1.5;

    strcpy(stocks[1].name, "Intergalactic Mining Ltd");
    stocks[1].currentPrice = 250.75;
    stocks[1].change = -0.5;

    strcpy(stocks[2].name, "Energy Nova");
    stocks[2].currentPrice = 78.90;
    stocks[2].change = 2.1;

    strcpy(stocks[3].name, "Quantum Computing Inc.");
    stocks[3].currentPrice = 135.95;
    stocks[3].change = 0.0;

    strcpy(stocks[4].name, "Space Exploration Technologies");
    stocks[4].currentPrice = 450.25;
    stocks[4].change = 3.75;
}

// Display the list of stocks
void displayStocks(const Stock stocks[], int count) {
    printf("\n*-*-*-*-*-*-*-*-*-*-*-*- STOCK MARKET TRACKER -*-*-*-*-*-*-*-*-*-*-*-*-*\n");
    printf("%-30s %-10s %-10s\n", "Company Name", "Current Price", "Change (%)");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = 0; i < count; ++i) {
        printf("%-30s $%-9.2f %-9.2f\n", stocks[i].name, stocks[i].currentPrice, stocks[i].change);
    }
    
    printf("--------------------------------------------------------------------\n");
}

// Update the stock prices randomly
void updateStockPrices(Stock stocks[], int count) {
    for (int i = 0; i < count; ++i) {
        float randomChange = ((rand() % 50) - 25) / 10.0; // Simulates a change between -2.5 and +2.5
        stocks[i].currentPrice += randomChange;
        stocks[i].change = randomChange; // Updating change to keep it simple
    }
}

// Display menu options for user interaction
void displayMenu() {
    printf("\nAvailable Options:\n");
    printf("1. Update Stock Prices\n");
    printf("2. Refresh Stock Prices\n");
    printf("3. View Stock Summary\n");
    printf("0. Exit\n");
}

// Handle user input choice
void handleUserChoice(int choice, Stock stocks[], int count) {
    switch(choice) {
        case 1:
            updateStockPrices(stocks, count);
            printf("Stock prices updated successfully!\n");
            break;
        case 2:
            printf("Refreshing stock prices...\n");
            sleep(1);
            updateStockPrices(stocks, count);
            printf("Stock prices refreshed successfully!\n");
            break;
        case 3:
            printf("Viewing detailed stock summary...\n");
            for (int i = 0; i < count; ++i) {
                printf("%s: $%.2f (Change: %.2f%%)\n", stocks[i].name, stocks[i].currentPrice, stocks[i].change);
            }
            break;
        default:
            printf("Invalid choice! Please try again.\n");
    }
}