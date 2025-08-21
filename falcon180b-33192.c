//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SYMBOLS 100
#define MAX_PRICES 500

typedef struct {
    char symbol[10];
    double price;
} Stock;

int main() {
    int numSymbols = 0;
    char input[100];
    Stock stocks[MAX_SYMBOLS];

    printf("Welcome to the Stock Market Tracker!\n");
    printf("Please enter the symbols and prices for the stocks you want to track:\n");

    while (numSymbols < MAX_SYMBOLS && fgets(input, sizeof(input), stdin)) {
        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        char symbol[10];
        strcpy(symbol, token);
        for (int i = 0; i < strlen(symbol); i++) {
            symbol[i] = toupper(symbol[i]);
        }

        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Invalid input for %s\n", symbol);
            continue;
        }

        double price = strtod(token, NULL);

        for (int i = 0; i < numSymbols; i++) {
            if (strcmp(stocks[i].symbol, symbol) == 0) {
                printf("Duplicate symbol: %s\n", symbol);
                return 1;
            }
        }

        strcpy(stocks[numSymbols].symbol, symbol);
        stocks[numSymbols].price = price;
        numSymbols++;
    }

    printf("\nTracking the following stocks:\n");
    for (int i = 0; i < numSymbols; i++) {
        printf("%s - $%.2f\n", stocks[i].symbol, stocks[i].price);
    }

    return 0;
}