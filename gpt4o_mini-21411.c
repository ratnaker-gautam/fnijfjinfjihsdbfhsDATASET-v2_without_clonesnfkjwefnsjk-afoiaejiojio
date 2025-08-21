//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPANIES 100
#define MAX_SYMBOL_LENGTH 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char symbol[MAX_SYMBOL_LENGTH];
    char name[MAX_NAME_LENGTH];
    float price;
    float change;
} Stock;

typedef struct {
    Stock stocks[MAX_COMPANIES];
    int count;
} StockMarket;

void initializeStockMarket(StockMarket *market) {
    market->count = 0;
}

void addStock(StockMarket *market, const char *symbol, const char *name, float price, float change) {
    if(market->count >= MAX_COMPANIES) {
        printf("Stock market is full! Cannot add more stocks.\n");
        return;
    }
    strcpy(market->stocks[market->count].symbol, symbol);
    strcpy(market->stocks[market->count].name, name);
    market->stocks[market->count].price = price;
    market->stocks[market->count].change = change;
    market->count++;
}

void displayStocks(const StockMarket *market) {
    printf("\n--- Stock Market Tracker ---\n");
    printf("%-10s %-30s %-10s %-10s\n", "Symbol", "Company Name", "Price", "Change");
    printf("---------------------------------------------------------------\n");
    for(int i = 0; i < market->count; i++) {
        printf("%-10s %-30s $%-9.2f %+-.2f%%\n", market->stocks[i].symbol, market->stocks[i].name, market->stocks[i].price, market->stocks[i].change);
    }
    printf("---------------------------------------------------------------\n");
}

void updateStock(StockMarket *market, const char *symbol, float newPrice) {
    for(int i = 0; i < market->count; i++) {
        if(strcmp(market->stocks[i].symbol, symbol) == 0) {
            float change = ((newPrice - market->stocks[i].price) / market->stocks[i].price) * 100;
            market->stocks[i].change = change;
            market->stocks[i].price = newPrice;
            printf("Updated %s: New Price: $%.2f, Change: %+0.2f%%\n", symbol, newPrice, change);
            return;
        }
    }
    printf("Stock symbol %s not found!\n", symbol);
}

void deleteStock(StockMarket *market, const char *symbol) {
    for(int i = 0; i < market->count; i++) {
        if(strcmp(market->stocks[i].symbol, symbol) == 0) {
            for(int j = i; j < market->count - 1; j++) {
                market->stocks[j] = market->stocks[j + 1];
            }
            market->count--;
            printf("Deleted stock %s from portfolio.\n", symbol);
            return;
        }
    }
    printf("Stock symbol %s not found to delete!\n", symbol);
}

void saveStockMarketData(const StockMarket *market) {
    FILE *file = fopen("stocks.txt", "w");
    if (file == NULL) {
        perror("Failed to open file for writing");
        return;
    }
    
    for (int i = 0; i < market->count; i++) {
        fprintf(file, "%s,%s,%.2f,%.2f\n", market->stocks[i].symbol, market->stocks[i].name, market->stocks[i].price, market->stocks[i].change);
    }
    
    fclose(file);
    printf("Stock market data saved to stocks.txt\n");
}

void readStockMarketData(StockMarket *market) {
    FILE *file = fopen("stocks.txt", "r");
    if (file == NULL) {
        perror("Failed to open file for reading");
        return;
    }
    
    char line[100];
    while (fgets(line, sizeof(line), file)) {
        char symbol[MAX_SYMBOL_LENGTH];
        char name[MAX_NAME_LENGTH];
        float price, change;
        
        sscanf(line, "%[^,],%[^,],%f,%f", symbol, name, &price, &change);
        addStock(market, symbol, name, price, change);
    }

    fclose(file);
    printf("Stock market data loaded from stocks.txt\n");
}

int main() {
    StockMarket market;
    initializeStockMarket(&market);
    
    readStockMarketData(&market);
    
    int choice;
    char symbol[MAX_SYMBOL_LENGTH];
    char name[MAX_NAME_LENGTH];
    float price, change;
    
    do {
        printf("\n--- Stock Market Menu ---\n");
        printf("1. Add Stock\n");
        printf("2. Update Stock\n");
        printf("3. Delete Stock\n");
        printf("4. Display Stocks\n");
        printf("5. Save Stock Data\n");
        printf("6. Load Stock Data\n");
        printf("0. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printf("Enter Stock Symbol: ");
                scanf("%s", symbol);
                printf("Enter Company Name: ");
                scanf(" %[^\n]", name);
                printf("Enter Price: ");
                scanf("%f", &price);
                printf("Enter Change: ");
                scanf("%f", &change);
                addStock(&market, symbol, name, price, change);
                break;
            case 2:
                printf("Enter Stock Symbol to update: ");
                scanf("%s", symbol);
                printf("Enter new Price: ");
                scanf("%f", &price);
                updateStock(&market, symbol, price);
                break;
            case 3:
                printf("Enter Stock Symbol to delete: ");
                scanf("%s", symbol);
                deleteStock(&market, symbol);
                break;
            case 4:
                displayStocks(&market);
                break;
            case 5:
                saveStockMarketData(&market);
                break;
            case 6:
                readStockMarketData(&market);
                break;
            case 0:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while(choice != 0);
    
    return 0;
}