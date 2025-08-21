//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char *name;
    int price;
    int volume;
} Stock;

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of stocks
    Stock stocks[] = {
        {"Apple", 100, 1000},
        {"Microsoft", 120, 900},
        {"Google", 140, 800},
        {"Amazon", 160, 700},
        {"Tesla", 180, 600},
    };

    // Print the initial stock prices
    printf("Initial stock prices:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s: %d\n", stocks[i].name, stocks[i].price);
    }

    // Simulate the stock market for 10 days
    for (int day = 1; day <= 10; day++) {
        // Update the stock prices
        for (int i = 0; i < 5; i++) {
            // Get a random change in price
            int change = rand() % 10 - 5;

            // Update the stock price
            stocks[i].price += change;

            // Update the stock volume
            stocks[i].volume += rand() % 100;
        }

        // Print the stock prices
        printf("Day %d stock prices:\n", day);
        for (int i = 0; i < 5; i++) {
            printf("%s: %d\n", stocks[i].name, stocks[i].price);
        }
    }

    return 0;
}