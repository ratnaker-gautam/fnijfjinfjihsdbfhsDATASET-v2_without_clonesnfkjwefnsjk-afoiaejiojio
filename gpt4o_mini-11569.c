//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to represent a stock
typedef struct Stock {
    char name[50];
    float price;
} Stock;

// Function to display the current stock prices
void displayStocks(Stock stocks[], int count) {
    printf("Oh, fair stocks of Verona, what news dost thou hold?\n");
    printf("Name\t\tPrice\n");
    printf("---------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t\t%.2f\n", stocks[i].name, stocks[i].price);
    }
    printf("---------------------------\n");
}

// Function to simulate price changes in the stocks
void updateStockPrices(Stock stocks[], int count) {
    srand(time(0)); // Seed for randomness
    for (int i = 0; i < count; i++) {
        // Change price by a random value between -5 to 5
        float change = ((rand() % 100) / 100.0) * 10 - 5; 
        stocks[i].price += change;
        if (stocks[i].price < 0) {
            stocks[i].price = 0; // Ensure price does not go negative
        }
    }
}

// Function to get stock price by name
float getStockPrice(Stock stocks[], int count, const char* name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            return stocks[i].price; // Return price if found
        }
    }
    return -1; // Return -1 if stock not found
}

int main() {
    // A tale of stocks, both tragic and merry
    Stock stocks[] = {
        {"Montague Corp", 100.00},
        {"Capulet Industries", 90.50},
        {"Veronian Exports", 75.25},
        {"Palace Traders", 50.75}
    };

    int count = sizeof(stocks) / sizeof(stocks[0]);
    char command[50];

    printf("A Stock Market Tracker of Romeo and Juliet\n");
    printf("Alas, the market doth change like the heart's desire!\n");

    while (1) {
        displayStocks(stocks, count);
        printf("Enter 'update' to see fortunes change, 'check [name]' to inquire, or 'exit' to depart: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "update") == 0) {
            updateStockPrices(stocks, count);
            printf("Oh, how fickle fortune's wheel doth turn!\n");
        } else if (strncmp(command, "check ", 6) == 0) {
            char stockName[50];
            sscanf(command + 6, "%s", stockName);
            float price = getStockPrice(stocks, count, stockName);
            if (price != -1) {
                printf("The price of %s is as gentle as love's whisper: %.2f\n", stockName, price);
            } else {
                printf("Alas! %s is a ghost in the halls of commerce.\n", stockName);
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Farewell, noble trader. May thy investments be ever fruitful!\n");
            break;
        } else {
            printf("Oh, what knave's folly lacks understanding of the market!\n");
        }
    }

    return 0;
}