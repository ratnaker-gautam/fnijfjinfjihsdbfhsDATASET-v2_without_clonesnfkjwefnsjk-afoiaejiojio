//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 10

typedef struct {
    char name[50];
    float price;
    float change;
    char symbol[10];
} Stock;

void printStock(const Stock *stock) {
    printf("Stock: %-10s | Symbol: %-5s | Price: $%9.2f | Change: %+6.2f%%\n", 
           stock->name, stock->symbol, stock->price, stock->change);
}

void updateStockData(Stock *stock) {
    // Simulate stock price changes.
    float randomPriceChange = (float)(rand() % 200 - 100) / 100.0; // Random change between -1.00 and +1.00
    stock->price += randomPriceChange;
    
    // Calculate percentage change
    stock->change = (randomPriceChange / (stock->price - randomPriceChange)) * 100;
}

void trackStocks(Stock stocks[], int stockCount) {
    printf("**********************************\n");
    printf("       Daily Stock Tracker        \n");
    printf("**********************************\n");

    // Start time for the day's tracking
    time_t startTime;
    time(&startTime);
    
    // Simulate tracking for a fixed period
    for (int i = 0; i < 5; i++) {
        printf("Time: %s", ctime(&startTime));

        for (int j = 0; j < stockCount; j++) {
            updateStockData(&stocks[j]);
            printStock(&stocks[j]);
        }

        // Wait for 2 seconds before next update
        printf("------ Next Update in 2 seconds ------\n");
        sleep(2);
    }
    
    printf("**********************************\n");
    printf("   End of Daily Stock Tracking    \n");
    printf("**********************************\n");
}

void initializeStocks(Stock stocks[]) {
    strcpy(stocks[0].name, "Acme Corp");
    stocks[0].price = 100.00;
    strcpy(stocks[0].symbol, "ACME");

    strcpy(stocks[1].name, "Globex Inc");
    stocks[1].price = 150.00;
    strcpy(stocks[1].symbol, "GLOBEX");

    strcpy(stocks[2].name, "Initech Ltd");
    stocks[2].price = 200.00;
    strcpy(stocks[2].symbol, "INIT");

    strcpy(stocks[3].name, "Umbrella Co");
    stocks[3].price = 250.00;
    strcpy(stocks[3].symbol, "UMBRE");

    strcpy(stocks[4].name, "Stark Industries");
    stocks[4].price = 300.00;
    strcpy(stocks[4].symbol, "STARK");

    strcpy(stocks[5].name, "Wayne Enterprises");
    stocks[5].price = 350.00;
    strcpy(stocks[5].symbol, "WAYNE");

    strcpy(stocks[6].name, "LexCorp");
    stocks[6].price = 400.00;
    strcpy(stocks[6].symbol, "LEX");

    strcpy(stocks[7].name, "Oscorp");
    stocks[7].price = 450.00;
    strcpy(stocks[7].symbol, "OSC");

    strcpy(stocks[8].name, "Stark Enterprises");
    stocks[8].price = 500.00;
    strcpy(stocks[8].symbol, "STEN");

    strcpy(stocks[9].name, "Pym Technologies");
    stocks[9].price = 550.00;
    strcpy(stocks[9].symbol, "PYM");
}

int main() {
    srand(time(NULL));

    Stock stocks[MAX_STOCKS];
    initializeStocks(stocks);
    
    trackStocks(stocks, MAX_STOCKS);

    return 0;
}