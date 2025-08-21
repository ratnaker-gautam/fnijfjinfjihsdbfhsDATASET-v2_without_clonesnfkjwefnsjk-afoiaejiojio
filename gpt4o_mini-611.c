//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_STOCKS 10
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    float price;
    int shares;
} Stock;

void displayStocks(Stock stocks[], int count) {
    printf("\n-----------------------------------\n");
    printf("| %-20s |   Price   |   Shares  |\n", "Stock Name");
    printf("-----------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-20s | $%7.2f |   %8d |\n", stocks[i].name, stocks[i].price, stocks[i].shares);
    }
    printf("-----------------------------------\n");
}

void addStock(Stock stocks[], int *count) {
    if (*count >= MAX_STOCKS) {
        printf("Maximum stocks reached!\n");
        return;
    }
    printf("Enter stock name: ");
    scanf("%s", stocks[*count].name);
    printf("Enter stock price: $");
    scanf("%f", &stocks[*count].price);
    printf("Enter number of shares: ");
    scanf("%d", &stocks[*count].shares);
    (*count)++;
    printf("Stock added successfully!\n");
}

void updateStock(Stock stocks[], int count) {
    char name[NAME_LENGTH];
    printf("Enter stock name to update: ");
    scanf("%s", name);

    for (int i = 0; i < count; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            printf("Enter new price: $");
            scanf("%f", &stocks[i].price);
            printf("Enter new number of shares: ");
            scanf("%d", &stocks[i].shares);
            printf("Stock updated successfully!\n");
            return;
        }
    }
    printf("Stock not found!\n");
}

void removeStock(Stock stocks[], int *count) {
    char name[NAME_LENGTH];
    printf("Enter stock name to remove: ");
    scanf("%s", name);

    for (int i = 0; i < *count; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            for (int j = i; j < *count - 1; j++) {
                stocks[j] = stocks[j + 1];
            }
            (*count)--;
            printf("Stock removed successfully!\n");
            return;
        }
    }
    printf("Stock not found!\n");
}

void trackMarket(Stock stocks[], int count) {
    printf("Welcome to the Stock Market Tracker!\n");

    while (1) {
        printf("\nChoose an operation:\n");
        printf("1. Display Stocks\n");
        printf("2. Add Stock\n");
        printf("3. Update Stock\n");
        printf("4. Remove Stock\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayStocks(stocks, count);
                break;
            case 2:
                addStock(stocks, &count);
                break;
            case 3:
                updateStock(stocks, count);
                break;
            case 4:
                removeStock(stocks, &count);
                break;
            case 5:
                printf("Exiting Stock Tracker. Have a great day!\n");
                exit(0);
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int stockCount = 0;

    // Simulate some initial stocks
    strcpy(stocks[0].name, "AAPL");
    stocks[0].price = 175.50;
    stocks[0].shares = 100;
    stockCount++;

    strcpy(stocks[1].name, "GOOGL");
    stocks[1].price = 2800.00;
    stocks[1].shares = 50;
    stockCount++;

    trackMarket(stocks, stockCount);

    return 0;
}