//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SYMBOLS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char symbol[MAX_NAME_LENGTH];
    char name[MAX_NAME_LENGTH];
    float price;
    int shares;
} Stock;

typedef struct {
    Stock stocks[MAX_SYMBOLS];
    int count;
} StockPortfolio;

void initPortfolio(StockPortfolio *portfolio) {
    portfolio->count = 0;
}

void addStock(StockPortfolio *portfolio, const char *symbol, 
              const char *name, float price, int shares) {
    if (portfolio->count < MAX_SYMBOLS) {
        strcpy(portfolio->stocks[portfolio->count].symbol, symbol);
        strcpy(portfolio->stocks[portfolio->count].name, name);
        portfolio->stocks[portfolio->count].price = price;
        portfolio->stocks[portfolio->count].shares = shares;
        portfolio->count++;
    } else {
        printf("Portfolio is full! Cannot add more stocks.\n");
    }
}

void updatePrice(StockPortfolio *portfolio, const char *symbol, float newPrice) {
    for (int i = 0; i < portfolio->count; i++) {
        if (strcmp(portfolio->stocks[i].symbol, symbol) == 0) {
            portfolio->stocks[i].price = newPrice;
            printf("Updated %s to new price: %.2f\n", symbol, newPrice);
            return;
        }
    }
    printf("Stock symbol %s not found!\n", symbol);
}

void displayPortfolio(const StockPortfolio *portfolio) {
    printf("Stock Portfolio:\n");
    for (int i = 0; i < portfolio->count; i++) {
        printf("Symbol: %s, Name: %s, Price: %.2f, Shares: %d\n",
               portfolio->stocks[i].symbol,
               portfolio->stocks[i].name,
               portfolio->stocks[i].price,
               portfolio->stocks[i].shares);
    }
    printf("Total Stocks: %d\n", portfolio->count);
}

float calculateTotalValue(const StockPortfolio *portfolio) {
    float totalValue = 0.0;
    for (int i = 0; i < portfolio->count; i++) {
        totalValue += portfolio->stocks[i].price * portfolio->stocks[i].shares;
    }
    return totalValue;
}

void randomPriceFluctuation(StockPortfolio *portfolio) {
    srand(time(NULL));
    for (int i = 0; i < portfolio->count; i++) {
        float fluctuation = ((rand() % 201) - 100) / 100.0;  // random fluctuation between -1.0 and 1.0
        updatePrice(portfolio, portfolio->stocks[i].symbol, 
                    portfolio->stocks[i].price + fluctuation);
    }
}

void menu() {
    printf("Stock Market Tracker Menu:\n");
    printf("1. Add Stock\n");
    printf("2. Update Stock Price\n");
    printf("3. Display Portfolio\n");
    printf("4. Calculate Total Portfolio Value\n");
    printf("5. Random Price Fluctuation\n");
    printf("6. Exit\n");
}

int main() {
    StockPortfolio portfolio;
    initPortfolio(&portfolio);

    int choice;
    char symbol[MAX_NAME_LENGTH], name[MAX_NAME_LENGTH];
    float price;
    int shares;

    while (1) {
        menu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter stock symbol: ");
                scanf("%s", symbol);
                printf("Enter stock name: ");
                scanf(" %[^\n]", name);
                printf("Enter stock price: ");
                scanf("%f", &price);
                printf("Enter number of shares: ");
                scanf("%d", &shares);
                addStock(&portfolio, symbol, name, price, shares);
                break;

            case 2:
                printf("Enter stock symbol to update: ");
                scanf("%s", symbol);
                printf("Enter new price: ");
                scanf("%f", &price);
                updatePrice(&portfolio, symbol, price);
                break;

            case 3:
                displayPortfolio(&portfolio);
                break;

            case 4:
                printf("Total Portfolio Value: %.2f\n", calculateTotalValue(&portfolio));
                break;

            case 5:
                randomPriceFluctuation(&portfolio);
                break;

            case 6:
                printf("Exiting the program.\n");
                exit(0);
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}