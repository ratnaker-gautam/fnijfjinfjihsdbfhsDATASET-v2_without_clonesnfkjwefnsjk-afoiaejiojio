//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    float change;
} Stock;

void displayStock(Stock stock) {
    printf("Stock Name: %s\n", stock.name);
    printf("Current Price: $%.2f\n", stock.price);
    printf("Price Change: $%.2f\n", stock.change);
}

void updateStockPrice(Stock* stock) {
    float fluctuation = ((rand() % 200) - 100) / 100.0;  // Random fluctuation between -1.0 and 1.0
    stock->change = fluctuation; 
    stock->price += fluctuation;
    if (stock->price < 0) stock->price = 0;  // Prevent negative prices
}

void initializeStocks(Stock stocks[], int count) {
    const char* names[] = {
        "Apple", "Google", "Amazon", "Facebook", "Microsoft",
        "Tesla", "IBM", "Netflix", "Intel", "NVIDIA"
    };

    for (int i = 0; i < count; i++) {
        strncpy(stocks[i].name, names[i % 10], MAX_NAME_LENGTH);
        stocks[i].price = (rand() % 1000) / 10.0 + 10;  // Random price between 10.0 and 100.0
        stocks[i].change = 0.0;
    }
}

void printAllStocks(Stock stocks[], int count) {
    printf("\n--- Stock Market Tracker ---\n");
    for (int i = 0; i < count; i++) {
        displayStock(stocks[i]);
        printf("\n");
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    srand(time(NULL));  // Seed the random number generator

    int stockCount = 10;
    initializeStocks(stocks, stockCount);

    int running = 1;
    while (running) {
        printAllStocks(stocks, stockCount);
      
        char command[10];
        printf("Enter command (update/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove trailing newline

        if (strcmp(command, "update") == 0) {
            for (int i = 0; i < stockCount; i++) {
                updateStockPrice(&stocks[i]);
            }
        } else if (strcmp(command, "exit") == 0) {
            running = 0;
        } else {
            printf("Unknown command. Please try again.\n");
        }
        
        printf("\nPress Enter to continue...\n");
        getchar();  // Wait for user input before next update
    }

    printf("Exiting the Stock Market Tracker. Goodbye!\n");
    return 0;
}