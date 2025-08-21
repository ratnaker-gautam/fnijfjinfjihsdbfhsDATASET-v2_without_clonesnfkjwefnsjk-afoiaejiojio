//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_SYMBOLS 100
#define MAX_HISTORY 1000

typedef struct {
    char symbol[10];
    double price;
    time_t timestamp;
} history_t;

history_t history[MAX_HISTORY];
int history_count = 0;

void add_history(char *symbol, double price) {
    strcpy(history[history_count].symbol, symbol);
    history[history_count].price = price;
    history[history_count].timestamp = time(NULL);
    history_count++;
}

void print_history() {
    printf("History:\n");
    for (int i = 0; i < history_count; i++) {
        printf("%s %.2f %s\n", history[i].symbol, history[i].price, ctime(&history[i].timestamp));
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Add some initial history
    add_history("AAPL", 150.50);
    add_history("GOOG", 1000.00);
    add_history("MSFT", 75.25);

    // Simulate stock market for 10 days
    for (int day = 1; day <= 10; day++) {
        printf("Day %d:\n", day);

        // Randomly change prices
        for (int i = 0; i < history_count; i++) {
            double change = rand() % 21 - 10;
            history[i].price += change;
            printf("%s: %.2f -> %.2f (+/- %.2f)\n", history[i].symbol, history[i].price - change, history[i].price, change);
        }

        // Add new history
        char symbol[10];
        sprintf(symbol, "STOCK%d", day);
        add_history(symbol, rand() % 101);
    }

    // Print final history
    print_history();

    return 0;
}