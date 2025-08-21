//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    float change;
} Stock;

void initializeStocks(Stock stocks[], int count) {
    const char *stockNames[] = {"AAPL", "GOOGL", "MSFT", "TSLA", "AMZN"};
    for (int i = 0; i < count; i++) {
        strncpy(stocks[i].name, stockNames[i % 5], MAX_NAME_LEN);
        stocks[i].price = (float)(rand() % 1000 + 1);
        stocks[i].change = ((float)(rand() % 200) - 100) / 100;  // Random change from -1 to 1
    }
}

void updateStockPrices(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        float changeFactor = ((float)(rand() % 500) - 250) / 1000;  // Change between -0.25 to 0.25
        stocks[i].price += stocks[i].price * changeFactor;
        if (stocks[i].price < 0.1) stocks[i].price = 0.1;  // Minimum price limit
        stocks[i].change = changeFactor * 100; // Update change percentage
    }
}

void displayStocks(Stock stocks[], int count) {
    printf("\n--------------------- Stock Market Tracker ---------------------\n");
    printf("%-10s %-10s %-10s\n", "Name", "Price", "Change (%)");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10s $%-9.2f %-10.2f\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("---------------------------------------------------------------\n");
}

void sortStocksByPrice(Stock stocks[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (stocks[j].price < stocks[j + 1].price) {
                Stock temp = stocks[j];
                stocks[j] = stocks[j + 1];
                stocks[j + 1] = temp;
            }
        }
    }
}

void saveStockDataToFile(Stock stocks[], int count) {
    FILE *file = fopen("stock_data.txt", "w");
    if (!file) {
        perror("Unable to open file");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %.2f %.2f\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    fclose(file);
}

int main() {
    srand(time(NULL));

    Stock stocks[MAX_STOCKS];
    int stockCount = 5; // Example with 5 stocks

    initializeStocks(stocks, stockCount);

    while (1) {
        updateStockPrices(stocks, stockCount);
        displayStocks(stocks, stockCount);

        sortStocksByPrice(stocks, stockCount);
        printf("\nStocks sorted by price.\n");
        displayStocks(stocks, stockCount);

        saveStockDataToFile(stocks, stockCount);
        printf("\nStock data saved to 'stock_data.txt'.\n");

        printf("\nPress enter to refresh or type 'exit' to quit: ");
        char command[10];
        fgets(command, sizeof(command), stdin);
        if (strncmp(command, "exit", 4) == 0) break;
        printf("\n");
    }

    return 0;
}