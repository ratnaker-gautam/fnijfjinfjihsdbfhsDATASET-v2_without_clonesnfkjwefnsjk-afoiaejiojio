//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    double price;
} Stock;

typedef struct {
    Stock stocks[MAX_STOCKS];
    int count;
} StockMarket;

void initializeMarket(StockMarket *market) {
    market->count = 0;
}

void addStock(StockMarket *market, const char *name, double price) {
    if (market->count >= MAX_STOCKS) {
        printf("Alas! The market hath reached its limit of stocks.\n");
        return;
    }
    strcpy(market->stocks[market->count].name, name);
    market->stocks[market->count].price = price;
    market->count++;
    printf("O fair stock! %s hath been added to the market at the price of %.2f.\n", name, price);
}

void displayStocks(StockMarket *market) {
    printf("Behold the stocks that dwell in our market:\n");
    for (int i = 0; i < market->count; i++) {
        printf("- %s: %.2f\n", market->stocks[i].name, market->stocks[i].price);
    }
}

void updateStockPrice(StockMarket *market, const char *name, double new_price) {
    for (int i = 0; i < market->count; i++) {
        if (strcmp(market->stocks[i].name, name) == 0) {
            market->stocks[i].price = new_price;
            printf("Verily! The price of %s hath changed to %.2f.\n", name, new_price);
            return;
        }
    }
    printf("Alas! The stock %s is not found within this realm.\n", name);
}

void removeStock(StockMarket *market, const char *name) {
    for (int i = 0; i < market->count; i++) {
        if (strcmp(market->stocks[i].name, name) == 0) {
            for (int j = i; j < market->count - 1; j++) {
                market->stocks[j] = market->stocks[j + 1];
            }
            market->count--;
            printf("O sweet stock! %s hath been removed from the market.\n", name);
            return;
        }
    }
    printf("Alas! No stock of the name %s dost exist in this market.\n", name);
}

void generateRandominess(StockMarket *market) {
    srand(time(0));
    for (int i = 0; i < market->count; i++) {
        double fluctuation = ((rand() % 200) - 100) / 100.0;
        market->stocks[i].price += fluctuation;
        printf("Henceforth, %s's price sways to %.2f.\n", market->stocks[i].name, market->stocks[i].price);
    }
}

int main() {
    StockMarket market;
    initializeMarket(&market);

    addStock(&market, "Montague Corp", 150.00);
    addStock(&market, "Capulet Enterprises", 200.00);
    addStock(&market, "Verona Ventures", 120.00);
    
    displayStocks(&market);

    updateStockPrice(&market, "Montague Corp", 155.50);
    updateStockPrice(&market, "Capulet Enterprises", 195.00);
    
    generateRandominess(&market);
    displayStocks(&market);
    
    removeStock(&market, "Verona Ventures");
    displayStocks(&market);

    return 0;
}