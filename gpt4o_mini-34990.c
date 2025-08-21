//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define NAME_LEN 50
#define FILE_NAME "stocks.txt"

typedef struct {
    char name[NAME_LEN];
    double price;
} Stock;

void addStock(Stock* stocks, int* stockCount);
void displayStocks(const Stock* stocks, int stockCount);
void saveStocks(const Stock* stocks, int stockCount);
void loadStocks(Stock* stocks, int* stockCount);
void clearBuffer();

int main() {
    Stock stocks[MAX_STOCKS];
    int stockCount = 0;

    loadStocks(stocks, &stockCount);

    int choice;
    while (1) {
        printf("\nStock Market Tracker Menu:\n");
        printf("1. Add Stock\n");
        printf("2. Display Stocks\n");
        printf("3. Save and Exit\n");
        printf("Choose an option (1-3): ");
        scanf("%d", &choice);
        clearBuffer();

        switch (choice) {
            case 1:
                addStock(stocks, &stockCount);
                break;
            case 2:
                displayStocks(stocks, stockCount);
                break;
            case 3:
                saveStocks(stocks, stockCount);
                printf("Exiting program. Data saved.\n");
                exit(0);
            default:
                printf("Invalid choice. Please choose again.\n");
        }
    }

    return 0;
}

void addStock(Stock* stocks, int* stockCount) {
    if (*stockCount >= MAX_STOCKS) {
        printf("Maximum stock limit reached. Cannot add more stocks.\n");
        return;
    }

    printf("Enter stock name: ");
    fgets(stocks[*stockCount].name, NAME_LEN, stdin);
    stocks[*stockCount].name[strcspn(stocks[*stockCount].name, "\n")] = 0; // Remove newline

    printf("Enter stock price: ");
    scanf("%lf", &stocks[*stockCount].price);
    clearBuffer();

    (*stockCount)++;
    printf("Stock added successfully!\n");
}

void displayStocks(const Stock* stocks, int stockCount) {
    if (stockCount == 0) {
        printf("No stocks available.\n");
        return;
    }

    printf("\nStocks:\n");
    for (int i = 0; i < stockCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, stocks[i].name, stocks[i].price);
    }
}

void saveStocks(const Stock* stocks, int stockCount) {
    FILE* file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        printf("Error saving stocks to file.\n");
        return;
    }

    for (int i = 0; i < stockCount; i++) {
        fprintf(file, "%s %.2f\n", stocks[i].name, stocks[i].price);
    }

    fclose(file);
    printf("Stocks saved to %s\n", FILE_NAME);
}

void loadStocks(Stock* stocks, int* stockCount) {
    FILE* file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf("No existing stock data found. Starting fresh.\n");
        return;
    }

    while (fscanf(file, "%49s %lf", stocks[*stockCount].name, &stocks[*stockCount].price) != EOF) {
        (*stockCount)++;
        if (*stockCount >= MAX_STOCKS) {
            break;
        }
    }

    fclose(file);
    printf("Stocks loaded successfully. Total stocks: %d\n", *stockCount);
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}