//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 5
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    float change;
} Stock;

void initializeStocks(Stock *stocks) {
    const char *names[MAX_STOCKS] = {"FunnyCorp", "WackyInc", "SillySoft", "ComedicTech", "JokeIndustries"};
    srand(time(NULL));

    for (int i = 0; i < MAX_STOCKS; i++) {
        strncpy(stocks[i].name, names[i], MAX_NAME_LENGTH);
        stocks[i].price = (rand() % 10000) / 100.0; // Price between 0 and 100
        stocks[i].change = ((rand() % 200) - 100) / 100.0; // Change between -1.00 and 1.00
    }
}

void printStocks(Stock *stocks) {
    printf("\n\t Stock Market Tracker - Where S smiles at Profits!\n");
    printf("---------------------------------------------------------\n");
    printf("| %-15s | Price  | Change   |\n", "Name");
    printf("---------------------------------------------------------\n");

    for (int i = 0; i < MAX_STOCKS; i++) {
        printf("| %-15s | $%.2f  | %+.2f%%  |\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    
    printf("---------------------------------------------------------\n");
}

void simulateMarketFluctuations(Stock *stocks) {
    for (int i = 0; i < MAX_STOCKS; i++) {
        float fluctuation = ((rand() % 201) - 100) / 100.0; // Random change between -1.0 and 1.0
        stocks[i].price += fluctuation;

        if (stocks[i].price < 0) {
            stocks[i].price = 0; // No one likes negative stocks!
        }

        // Update change
        stocks[i].change += fluctuation;
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    initializeStocks(stocks);

    char action;
    printf("Welcome to the Stock Market Tracker! Press 'v' to view the stocks or 'q' to quit.  \n");

    while (1) {
        // Waiting for user input
        scanf(" %c", &action);
        
        if (action == 'v') {
            printStocks(stocks);
            simulateMarketFluctuations(stocks);
            printf("Markets have been as fickle as a cat on a hot tin roof. They moved!\n");
        } else if (action == 'q') {
            printf("Thanks for stopping by! Don't forget to save some jokes on your way out!\n");
            break;
        } else {
            printf("Invalid action! Type 'v' to view stocks or 'q' to quit. Easy peasy!\n");
        }
        
        printf("\nHit 'v' to view the stocks again or 'q' to quit. Only two choices, so pick wisely!\n");
    }

    return 0;
}