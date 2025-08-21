//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20
#define MAX_SYMBOL_LEN 10
#define MAX_PRICE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    char price[MAX_PRICE_LEN];
} stock_t;

int main() {
    int num_stocks;
    printf("Enter the number of stocks to track: ");
    scanf("%d", &num_stocks);

    stock_t stocks[num_stocks];

    for (int i = 0; i < num_stocks; i++) {
        printf("Enter the name of stock %d: ", i+1);
        scanf("%s", stocks[i].name);
        printf("Enter the symbol of stock %d: ", i+1);
        scanf("%s", stocks[i].symbol);
        printf("Enter the current price of stock %d: ", i+1);
        scanf("%s", stocks[i].price);
    }

    int choice;
    while (1) {
        printf("\n1. Display all stocks\n2. Search for a stock by name\n3. Search for a stock by symbol\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                for (int i = 0; i < num_stocks; i++) {
                    printf("\nStock %d:\nName: %s\nSymbol: %s\nPrice: %s\n", i+1, stocks[i].name, stocks[i].symbol, stocks[i].price);
                }
                break;
            case 2:
                printf("Enter the name of the stock to search: ");
                scanf("%s", stocks[0].name);
                for (int i = 1; i < num_stocks; i++) {
                    if (strcmp(stocks[i].name, stocks[0].name) == 0) {
                        printf("\nStock %d:\nName: %s\nSymbol: %s\nPrice: %s\n", i+1, stocks[i].name, stocks[i].symbol, stocks[i].price);
                    }
                }
                break;
            case 3:
                printf("Enter the symbol of the stock to search: ");
                scanf("%s", stocks[0].symbol);
                for (int i = 1; i < num_stocks; i++) {
                    if (strcmp(stocks[i].symbol, stocks[0].symbol) == 0) {
                        printf("\nStock %d:\nName: %s\nSymbol: %s\nPrice: %s\n", i+1, stocks[i].name, stocks[i].symbol, stocks[i].price);
                    }
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}