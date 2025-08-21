//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    float change;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} StockPortfolio;

void addStock(StockPortfolio *portfolio, const char *name, float price, float change) {
    if (portfolio->count < MAX_STOCKS) {
        Stock newStock;
        strncpy(newStock.name, name, MAX_NAME_LENGTH);
        newStock.price = price;
        newStock.change = change;
        portfolio->stocks[portfolio->count++] = newStock;
    } else {
        printf("Portfolio is full! Cannot add more stocks.\n");
    }
}

void displayStocks(const StockPortfolio *portfolio) {
    printf("\nStock Portfolio:\n");
    printf("--------------------------------------------------\n");
    printf("| %-30s | Price      | Change    |\n", "Name");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < portfolio->count; i++) {
        printf("| %-30s | %.2f      | %.2f%%    |\n", portfolio->stocks[i].name, portfolio->stocks[i].price, portfolio->stocks[i].change);
    }
    printf("--------------------------------------------------\n");
}

void updateStock(StockPortfolio *portfolio, const char *name, float newPrice, float newChange) {
    for (int i = 0; i < portfolio->count; i++) {
        if (strcmp(portfolio->stocks[i].name, name) == 0) {
            portfolio->stocks[i].price = newPrice;
            portfolio->stocks[i].change = newChange;
            printf("Stock %s updated successfully.\n", name);
            return;
        }
    }
    printf("Stock %s not found in the portfolio.\n", name);
}

void simulateMarketChanges(StockPortfolio *portfolio) {
    srand(time(NULL));
    for (int i = 0; i < portfolio->count; i++) {
        float randomChange = ((float)(rand() % 200) - 100) / 100;  // Random change between -1.00 and 0.99
        portfolio->stocks[i].price += randomChange;
        portfolio->stocks[i].change = (randomChange / portfolio->stocks[i].price) * 100;  // Update percentage change
    }
}

int main() {
    StockPortfolio myPortfolio = { .count = 0 };

    addStock(&myPortfolio, "Apple Inc.", 150.00, 0);
    addStock(&myPortfolio, "Google LLC", 2800.00, 0);
    addStock(&myPortfolio, "Tesla Inc.", 700.00, 0);
    addStock(&myPortfolio, "Amazon.com Inc.", 3300.00, 0);
    addStock(&myPortfolio, "Microsoft Corp.", 290.00, 0);

    displayStocks(&myPortfolio);

    int choice;
    char stockName[MAX_NAME_LENGTH];
    float newPrice, newChange;

    do {
        printf("\nMenu:\n");
        printf("1. Display Portfolio\n");
        printf("2. Update Stock\n");
        printf("3. Simulate Market Changes\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayStocks(&myPortfolio);
                break;
            case 2:
                printf("Enter stock name to update: ");
                scanf("%s", stockName);
                printf("Enter new price: ");
                scanf("%f", &newPrice);
                printf("Enter new change (%): ");
                scanf("%f", &newChange);
                updateStock(&myPortfolio, stockName, newPrice, newChange);
                break;
            case 3:
                simulateMarketChanges(&myPortfolio);
                printf("Market changes simulated.\n");
                break;
            case 4:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}