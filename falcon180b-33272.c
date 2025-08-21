//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50
#define MAX_SYMBOL_LEN 20
#define MAX_PRICE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    char price[MAX_PRICE_LEN];
} stock_t;

stock_t stocks[MAX_STOCKS];

int num_stocks = 0;

void add_stock() {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    char price[MAX_PRICE_LEN];

    printf("Enter the name of the stock: ");
    scanf("%s", name);

    printf("Enter the symbol of the stock: ");
    scanf("%s", symbol);

    printf("Enter the price of the stock: ");
    scanf("%s", price);

    strcpy(stocks[num_stocks].name, name);
    strcpy(stocks[num_stocks].symbol, symbol);
    strcpy(stocks[num_stocks].price, price);

    num_stocks++;
}

void remove_stock() {
    int index;

    printf("Enter the index of the stock to remove: ");
    scanf("%d", &index);

    if (index >= 0 && index < num_stocks) {
        num_stocks--;

        for (int i = index; i < num_stocks; i++) {
            strcpy(stocks[i].name, stocks[i + 1].name);
            strcpy(stocks[i].symbol, stocks[i + 1].symbol);
            strcpy(stocks[i].price, stocks[i + 1].price);
        }
    }
}

void display_stocks() {
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%s\t%s\n", stocks[i].name, stocks[i].symbol, stocks[i].price);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].symbol[0] = '\0';
        stocks[i].price[0] = '\0';
    }

    num_stocks = 0;

    int choice;
    do {
        printf("1. Add stock\n");
        printf("2. Remove stock\n");
        printf("3. Display stocks\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_stock();
                break;
            case 2:
                remove_stock();
                break;
            case 3:
                display_stocks();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 4);

    return 0;
}