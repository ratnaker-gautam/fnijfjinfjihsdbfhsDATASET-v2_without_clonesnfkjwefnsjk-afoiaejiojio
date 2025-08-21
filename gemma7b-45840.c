//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_Stocks 10

typedef struct Stock {
    char name[20];
    double price;
    double change;
    double volatility;
} Stock;

int main() {

    Stock stocks[MAX_Stocks];
    char menuChoice;

    // Initialize the stock list
    for (int i = 0; i < MAX_Stocks; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].price = 0.0;
        stocks[i].change = 0.0;
        stocks[i].volatility = 0.0;
    }

    // Display the main menu
    printf("Welcome to the Wall Street Dream Machine!\n");
    printf("Please select an option:\n");
    printf("1. Add Stock\n");
    printf("2. View Stocks\n");
    printf("3. Exit\n");

    // Get the user's menu choice
    scanf(" %c", &menuChoice);

    // Process the user's menu choice
    switch (menuChoice) {
        case '1':
            // Add a stock
            addStock(stocks);
            break;
        case '2':
            // View stocks
            viewStocks(stocks);
            break;
        case '3':
            // Exit
            exit(0);
            break;
        default:
            // Invalid input
            printf("Invalid input.\n");
            break;
    }

    return 0;
}

void addStock(Stock *stocks) {
    // Get the stock name, price, change, and volatility
    printf("Enter the stock name:");
    scanf(" %s", stocks->name);

    printf("Enter the stock price:");
    scanf(" %lf", &stocks->price);

    printf("Enter the stock change:");
    scanf(" %lf", &stocks->change);

    printf("Enter the stock volatility:");
    scanf(" %lf", &stocks->volatility);

    // Increment the number of stocks
    stocks++;
}

void viewStocks(Stock *stocks) {
    // Display the list of stocks
    for (int i = 0; i < MAX_Stocks; i++) {
        if (stocks[i].name[0] != '\0') {
            printf("Name: %s\n", stocks[i].name);
            printf("Price: %.2lf\n", stocks[i].price);
            printf("Change: %.2lf\n", stocks[i].change);
            printf("Volatility: %.2lf\n", stocks[i].volatility);
            printf("\n");
        }
    }
}