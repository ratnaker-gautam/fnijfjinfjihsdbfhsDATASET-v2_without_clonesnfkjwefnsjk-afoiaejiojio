//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_DIGITS 8

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    double price;
    int volume;
    time_t timestamp;
} Stock;

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;
    FILE *data_file = fopen("stock_data.txt", "r");

    if (data_file == NULL) {
        printf("Error: could not open data file.\n");
        return 1;
    }

    while (num_stocks < MAX_STOCKS && fscanf(data_file, "%s %s %.*f %d %ld\n", stocks[num_stocks].name, stocks[num_stocks].symbol, &stocks[num_stocks].price, &stocks[num_stocks].volume, &stocks[num_stocks].timestamp) == 5) {
        num_stocks++;
    }

    fclose(data_file);

    while (1) {
        system("clear");

        printf("Stock Market Tracker\n");
        printf("===================\n");

        for (int i = 0; i < num_stocks; i++) {
            printf("%s (%s) - $%.2f (%d shares)\n", stocks[i].name, stocks[i].symbol, stocks[i].price, stocks[i].volume);
        }

        time_t current_time = time(NULL);
        for (int i = 0; i < num_stocks; i++) {
            if (difftime(current_time, stocks[i].timestamp) > 60 * 60 * 24) {
                // Remove stock if it hasn't been updated in over a day
                for (int j = i; j < num_stocks - 1; j++) {
                    stocks[j] = stocks[j + 1];
                }
                num_stocks--;
                i--;
            }
        }

        printf("\nPress any key to refresh...\n");
        getchar();
    }

    return 0;
}