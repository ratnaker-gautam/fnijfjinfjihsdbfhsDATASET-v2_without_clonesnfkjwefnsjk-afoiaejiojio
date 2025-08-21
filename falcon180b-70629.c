//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_DIGITS 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int change;
} Stock;

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;
    char input[100];
    int i;

    // Initialize stocks
    for (i = 0; i < MAX_STOCKS; i++) {
        strcpy(stocks[i].name, "");
        strcpy(stocks[i].symbol, "");
        stocks[i].price = 0;
        stocks[i].change = 0;
    }

    // Read input
    printf("Enter stock information (name, symbol, price):\n");
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *name = strtok(input, ",");
        char *symbol = strtok(NULL, ",");
        double price = atof(strtok(NULL, ","));

        // Check if stock already exists
        for (i = 0; i < num_stocks; i++) {
            if (strcmp(stocks[i].symbol, symbol) == 0) {
                printf("Stock already exists.\n");
                break;
            }
        }

        // Add new stock
        if (i == num_stocks) {
            strcpy(stocks[num_stocks].name, name);
            strcpy(stocks[num_stocks].symbol, symbol);
            stocks[num_stocks].price = price;
            stocks[num_stocks].change = 0;
            num_stocks++;
        }
    }

    // Calculate changes
    for (i = 0; i < num_stocks; i++) {
        stocks[i].change = (int)round((stocks[i].price - 0) * 100) / 100;
    }

    // Print stocks
    printf("Stocks:\n");
    for (i = 0; i < num_stocks; i++) {
        printf("%s (%s): $%.2f (%+d%%)\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].change);
    }

    return 0;
}