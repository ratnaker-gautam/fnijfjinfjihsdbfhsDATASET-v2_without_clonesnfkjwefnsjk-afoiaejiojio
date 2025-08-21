//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STOCKS 10
#define MAX_NAME_LENGTH 20

typedef struct Stock {
    char name[MAX_NAME_LENGTH];
    double price;
    double change;
} Stock;

void displayStock(Stock stock) {
    printf("Stock: %s | Price: $%.2f | Change: %.2f%%\n", stock.name, stock.price, stock.change);
}

double generateStockPriceChange() {
    return ((rand() % 200) - 100) / 100.0; // Generates change between -1.00 and +1.00
}

void updateStockPrice(Stock *stock) {
    stock->change = generateStockPriceChange();
    stock->price += stock->change;
    if (stock->price < 0) stock->price = 0; // No one likes negative money!
}

void initializeStocks(Stock stocks[], int count) {
    const char *stockNames[] = {"MooCorp", "Bunny Inc.", "Lazy Dog Ltd.", "Snail Solutions", 
                                 "Why Not Enterprises", "Infinite Loops", "CoffeeBeans Co.", 
                                 "Unicorn Holdings", "Banana Tech", "QuantumPickle LLC"};
    
    for (int i = 0; i < count; i++) {
        strcpy(stocks[i].name, stockNames[i]);
        stocks[i].price = (rand() % 1000) / 10.0 + 1; // Initial price between $0.1 and $100
        stocks[i].change = 0.0;
    }
}

void simulateMarketDay(Stock stocks[], int count) {
    printf("\n=== Simulating A Wild Day In The Stock Market ===\n");
    for (int i = 0; i < count; i++) {
        updateStockPrice(&stocks[i]);
        displayStock(stocks[i]);
    }
}

int main() {
    srand(time(NULL));

    Stock stocks[MAX_STOCKS];
    int stockCount = 10;

    printf("Welcome to the Wacky Stock Market Tracker!\n");

    initializeStocks(stocks, stockCount);
    simulateMarketDay(stocks, stockCount);

    char playAgain;
    do {
        printf("\nWould you like to simulate another day? (Y/N): ");
        scanf(" %c", &playAgain); // The space before %c handles the newline from previous input

        if (playAgain == 'Y' || playAgain == 'y') {
            simulateMarketDay(stocks, stockCount);
        } else if (playAgain == 'N' || playAgain == 'n') {
            printf("Thanks for playing! Always invest wisely, or not at all! Bye!\n");
        } else {
            printf("I didn't catch that, but hey, who needs rules?\n");
        }
    } while (playAgain == 'Y' || playAgain == 'y');

    return 0;
}