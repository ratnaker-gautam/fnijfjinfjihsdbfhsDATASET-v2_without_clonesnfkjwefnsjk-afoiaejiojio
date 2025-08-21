//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: retro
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
    int volume;
} Stock;

void displayMenu() {
    printf("\n--- Stock Market Tracker ---\n");
    printf("1. Display stocks\n");
    printf("2. Update stock prices\n");
    printf("3. Add a new stock\n");
    printf("4. Exit\n");
    printf("---------------------------\n");
}

void displayStocks(Stock stocks[], int count) {
    printf("\nCurrent Stock Prices:\n");
    printf("%-20s %-10s %-10s %-10s\n", "Stock Name", "Price", "Change", "Volume");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s $%-9.2f %%-10.2f %d\n", stocks[i].name, stocks[i].price, stocks[i].change, stocks[i].volume);
    }
}

void updateStockPrices(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        float randomChange = ((float)rand() / RAND_MAX) * 10 - 5; // Generate random change within -5 to +5
        stocks[i].price += randomChange;
        stocks[i].change = randomChange;
    }
    printf("\nStock prices updated!\n");
}

void addNewStock(Stock stocks[], int *count) {
    if (*count >= MAX_STOCKS) {
        printf("Cannot add more stocks. Maximum limit reached.\n");
        return;
    }

    Stock newStock;
    printf("Enter stock name: ");
    scanf("%s", newStock.name);
    printf("Enter initial price: ");
    scanf("%f", &newStock.price);
    printf("Enter initial volume: ");
    scanf("%d", &newStock.volume);
    newStock.change = 0.0;

    stocks[*count] = newStock;
    (*count)++;
    printf("New stock added!\n");
}

int main() {
    srand(time(NULL));
    Stock stocks[MAX_STOCKS];
    int stockCount = 0;
    int choice;

    // Prepopulate some stocks for demo
    strncpy(stocks[0].name, "AAPL", NAME_LENGTH);
    stocks[0].price = 150.00;
    stocks[0].change = 0.0;
    stocks[0].volume = 1000000;
    stockCount++;
    
    strncpy(stocks[1].name, "GOOGL", NAME_LENGTH);
    stocks[1].price = 2800.00;
    stocks[1].change = 0.0;
    stocks[1].volume = 750000;
    stockCount++;

    strncpy(stocks[2].name, "AMZN", NAME_LENGTH);
    stocks[2].price = 3400.00;
    stocks[2].change = 0.0;
    stocks[2].volume = 500000;
    stockCount++;

    do {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayStocks(stocks, stockCount);
                break;
            case 2:
                updateStockPrices(stocks, stockCount);
                break;
            case 3:
                addNewStock(stocks, &stockCount);
                break;
            case 4:
                printf("Exiting... Thank you for using the Stock Market Tracker!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}