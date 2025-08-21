//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define NAME_SIZE 30

typedef struct {
    char name[NAME_SIZE];
    float price;
    float change; // Change in price
} Stock;

void initializeStocks(Stock stocks[], int *count) {
    strcpy(stocks[0].name, "Apple");
    stocks[0].price = 150.00;
    stocks[0].change = 0.00;
    
    strcpy(stocks[1].name, "Amazon");
    stocks[1].price = 3200.00;
    stocks[1].change = 0.00;
    
    strcpy(stocks[2].name, "Tesla");
    stocks[2].price = 700.00;
    stocks[2].change = 0.00;
    
    *count = 3; // 3 stocks initialized
}

void displayStocks(Stock stocks[], int count) {
    printf("\nStock Market Tracker\n");
    printf("----------------------\n");
    for(int i = 0; i < count; i++) {
        printf("%d. %-10s | Price: $%.2f | Change: $%.2f\n", i + 1, stocks[i].name, stocks[i].price, stocks[i].change);
    }
}

void updateStockPrices(Stock stocks[], int count) {
    srand(time(0));
    
    for(int i = 0; i < count; i++) {
        float fluctuation = (float)(rand() % 200 - 100) / 100; // Random fluctuation between -1.00 and 1.00
        stocks[i].change = fluctuation;
        stocks[i].price += fluctuation;
        
        if (stocks[i].price < 0) {
            stocks[i].price = 0; // Prevent negative prices
        }
    }
}

void addStock(Stock stocks[], int *count) {
    if (*count >= MAX_STOCKS) {
        printf("Cannot add more stocks. Maximum limit reached.\n");
        return;
    }

    Stock newStock;
    printf("Enter name of the new stock: ");
    scanf("%s", newStock.name);
    
    printf("Enter initial price of the new stock: ");
    scanf("%f", &newStock.price);
    newStock.change = 0.00;

    stocks[*count] = newStock;
    (*count)++;
}

void removeStock(Stock stocks[], int *count) {
    int index;
    displayStocks(stocks, *count);
    printf("Enter the stock number to remove: ");
    scanf("%d", &index);

    if (index < 1 || index > *count) {
        printf("Invalid stock number!\n");
        return;
    }

    for (int i = index - 1; i < *count - 1; i++) {
        stocks[i] = stocks[i + 1]; // Shift stocks down
    }
    (*count)--; // Reduce stock count
}

int main() {
    Stock stocks[MAX_STOCKS];
    int count = 0;
    int choice;

    initializeStocks(stocks, &count);

    while (1) {
        printf("\nMenu:\n");
        printf("1. Display Stocks\n");
        printf("2. Update Stock Prices\n");
        printf("3. Add New Stock\n");
        printf("4. Remove Stock\n");
        printf("5. Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayStocks(stocks, count);
                break;
            case 2:
                updateStockPrices(stocks, count);
                printf("Stock prices updated!\n");
                break;
            case 3:
                addStock(stocks, &count);
                break;
            case 4:
                removeStock(stocks, &count);
                break;
            case 5:
                printf("Exiting.\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}