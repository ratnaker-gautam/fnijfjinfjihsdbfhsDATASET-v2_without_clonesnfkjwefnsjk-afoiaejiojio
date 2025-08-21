//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SYMBOLS 100
#define MAX_HISTORY 1000

// Struct to hold stock data
typedef struct {
    char symbol[10];
    double price;
    time_t timestamp;
} stock_t;

// Function to compare two stocks based on their symbols
int compare_symbols(const void *a, const void *b) {
    const stock_t *stock1 = (const stock_t *)a;
    const stock_t *stock2 = (const stock_t *)b;

    return strcmp(stock1->symbol, stock2->symbol);
}

// Function to compare two stocks based on their timestamps
int compare_timestamps(const void *a, const void *b) {
    const stock_t *stock1 = (const stock_t *)a;
    const stock_t *stock2 = (const stock_t *)b;

    return difftime(stock2->timestamp, stock1->timestamp);
}

int main() {
    // Initialize array of stocks
    stock_t stocks[MAX_SYMBOLS];
    int num_stocks = 0;

    // Read in CSV file of stock data
    FILE *fp = fopen("stock_data.csv", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    char line[1000];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }

        strcpy(stocks[num_stocks].symbol, token);
        token = strtok(NULL, ",");
        stocks[num_stocks].price = atof(token);
        stocks[num_stocks].timestamp = time(NULL);

        num_stocks++;
    }

    fclose(fp);

    // Sort stocks by symbol
    qsort(stocks, num_stocks, sizeof(stock_t), compare_symbols);

    // Print out stock data
    printf("Stock Data:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s %.2f %s\n", stocks[i].symbol, stocks[i].price, ctime(&stocks[i].timestamp));
    }

    // Sort stocks by timestamp
    qsort(stocks, num_stocks, sizeof(stock_t), compare_timestamps);

    // Print out stock history
    printf("\nStock History:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s %.2f %s\n", stocks[i].symbol, stocks[i].price, ctime(&stocks[i].timestamp));
    }

    return 0;
}