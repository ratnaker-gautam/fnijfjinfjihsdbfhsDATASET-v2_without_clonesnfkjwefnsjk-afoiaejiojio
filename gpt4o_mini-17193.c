//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 50
#define STOCK_NAME_LENGTH 20
#define TIMESTAMP_LENGTH 30

typedef struct {
    char name[STOCK_NAME_LENGTH];
    float price;
    float change;
    char timestamp[TIMESTAMP_LENGTH];
} Stock;

void generate_random_data(Stock *stock) {
    stock->price = (float)(rand() % 10000) / 100; // Stock price between 0.0 and 100.00
    stock->change = ((float)(rand() % 200) - 100) / 100; // Change between -1.00 and +1.00
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(stock->timestamp, TIMESTAMP_LENGTH, "%Y-%m-%d %H:%M:%S", t);
}

void display_stock(const Stock *stock) {
    printf("| %-15s | $%-8.2f | %6.2f%% | %s |\n", stock->name, stock->price, stock->change, stock->timestamp);
}

int main() {
    srand(time(NULL));
    Stock stock_market[MAX_STOCKS];
    int stock_count = 5;

    // Sample stock names
    char *sample_stocks[] = {"NeoTech", "Galactic Energy", "Quantum AI", "Lunar Mining", "Stellar Foods"};

    // Generate stock data
    for (int i = 0; i < stock_count; i++) {
        strcpy(stock_market[i].name, sample_stocks[i]);
        generate_random_data(&stock_market[i]);
    }

    // Main loop for displaying stock market data
    char command[20];
    while (1) {
        printf("\n----- Futuristic Stock Market Tracker -----\n");
        printf("| Stock Name       | Price      | Change  | Last Updated      |\n");
        printf("--------------------------------------------------------------\n");
        for (int i = 0; i < stock_count; i++) {
            display_stock(&stock_market[i]);
        }
        printf("--------------------------------------------------------------\n");
        printf("Enter command (update/exit): ");
        scanf("%s", command);

        if (strcmp(command, "update") == 0) {
            // Update stock data
            for (int i = 0; i < stock_count; i++) {
                generate_random_data(&stock_market[i]);
            }
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command! Please enter 'update' or 'exit'.\n");
        }
    }

    printf("Exiting Futuristic Stock Market Tracker. Goodbye!\n");
    return 0;
}