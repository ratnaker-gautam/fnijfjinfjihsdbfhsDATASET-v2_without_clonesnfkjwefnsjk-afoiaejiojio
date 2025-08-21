//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_STOCKS 10
#define MAX_NAME_LENGTH 20
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    float change;
} Stock;

void initializeStocks(Stock stocks[], int count) {
    const char *stockNames[] = {
        "NeuroLink", "CyberCorp", "ArchiTech", "GenSynth", 
        "ByteWare", "NanoGrid", "DataPulse", "QuantumHub", 
        "HoloDynamics", "FusionNet"
    };
    srand(time(NULL));

    for (int i = 0; i < count; i++) {
        strncpy(stocks[i].name, stockNames[i], MAX_NAME_LENGTH);
        stocks[i].price = (rand() % 10000) / 100.0;  // Random price between 0 and 100
        stocks[i].change = (rand() % 200 - 100) / 100.0;  // Random change between -1.0 and 1.0
    }
}

void printStockData(const Stock stocks[], int count) {
    printf("\n---- Cyberpunk Stock Market Tracker ----\n");
    printf("| %-15s | %-10s | %-10s |\n", "Stock Name", "Price", "Change");
    printf("-----------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("| %-15s | $%-9.2f | %+7.2f |\n", 
                stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("-----------------------------------------\n");
}

void updateStockPrices(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        float priceChange = ((rand() % 200 - 100) / 100.0) * 0.5; // Change by -0.5 to +0.5
        stocks[i].price += priceChange;
        stocks[i].change = priceChange; // Update change
    }
}

void displayInstructions() {
    printf("Welcome to the Cyberpunk Stock Market Tracker.\n");
    printf("Commands:\n");
    printf("  [U] Update stock prices\n");
    printf("  [P] Print stock data\n");
    printf("  [Q] Quit\n");
    printf("-----------------------------------------\n");
}

int main() {
    Stock stocks[MAX_STOCKS];
    initializeStocks(stocks, MAX_STOCKS);
    
    char command;
    while (1) {
        displayInstructions();
        printf("Enter command: ");
        scanf(" %c", &command);

        switch (command) {
            case 'U':
            case 'u':
                updateStockPrices(stocks, MAX_STOCKS);
                printf("Stock prices updated!\n");
                break;
            case 'P':
            case 'p':
                printStockData(stocks, MAX_STOCKS);
                break;
            case 'Q':
            case 'q':
                printf("Exiting... Live long and prosper in the neon glow!\n");
                exit(0);
            default:
                printf("Invalid command! Try again.\n");
                break;
        }
        sleep(1); // Give a break before next input
    }
    return 0;
}