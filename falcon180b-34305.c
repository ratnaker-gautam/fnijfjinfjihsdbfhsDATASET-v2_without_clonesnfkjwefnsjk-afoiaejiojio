//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 10
#define MAX_VOLUME_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    char price[MAX_PRICE_LEN];
    char volume[MAX_VOLUME_LEN];
} Stock;

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    char input[100];
    while (num_stocks < MAX_STOCKS) {
        printf("Enter stock information (name symbol price volume): ");
        fgets(input, sizeof(input), stdin);

        char *name = strtok(input, " ");
        char *symbol = strtok(NULL, " ");
        char *price = strtok(NULL, " ");
        char *volume = strtok(NULL, " ");

        if (name && symbol && price && volume) {
            strncpy(stocks[num_stocks].name, name, MAX_NAME_LEN);
            strncpy(stocks[num_stocks].symbol, symbol, MAX_SYMBOL_LEN);
            strncpy(stocks[num_stocks].price, price, MAX_PRICE_LEN);
            strncpy(stocks[num_stocks].volume, volume, MAX_VOLUME_LEN);

            num_stocks++;
        }
    }

    printf("\nStock Market Tracker\n\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("Name: %s\n", stocks[i].name);
        printf("Symbol: %s\n", stocks[i].symbol);
        printf("Price: $%s\n", stocks[i].price);
        printf("Volume: %s\n\n", stocks[i].volume);
    }

    return 0;
}