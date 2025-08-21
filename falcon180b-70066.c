//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 10
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    char price[MAX_PRICE_LENGTH];
} stock_t;

int main() {
    int num_stocks = 0;
    stock_t stocks[MAX_STOCKS];

    // Initialize the stocks array
    for (int i = 0; i < MAX_STOCKS; i++) {
        strcpy(stocks[i].name, "");
        strcpy(stocks[i].symbol, "");
        strcpy(stocks[i].price, "");
    }

    // Read in the stock data from a file
    FILE *fp = fopen("stock_data.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_NAME_LENGTH + MAX_SYMBOL_LENGTH + MAX_PRICE_LENGTH + 2];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }
        strcpy(stocks[num_stocks].name, token);

        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }
        strcpy(stocks[num_stocks].symbol, token);

        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }
        strcpy(stocks[num_stocks].price, token);

        num_stocks++;
    }

    fclose(fp);

    // Sort the stocks by name
    for (int i = 0; i < num_stocks - 1; i++) {
        for (int j = i + 1; j < num_stocks; j++) {
            if (strcmp(stocks[i].name, stocks[j].name) > 0) {
                stock_t temp = stocks[i];
                stocks[i] = stocks[j];
                stocks[j] = temp;
            }
        }
    }

    // Print out the sorted stock data
    printf("Sorted by name:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s (%s) - $%s\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }

    return 0;
}