//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 50
#define MAX_NAME_LEN 20
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} Stock;

void addStock(Stock stocks[], char name[], float price) {
    int i;

    for (i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].price == 0.0) {
            strcpy(stocks[i].name, name);
            stocks[i].price = price;
            break;
        }
    }
}

void printStocks(Stock stocks[]) {
    int i;

    printf("\nCurrent Stock Prices:\n");
    for (i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].price != 0.0) {
            printf("%s: %.2f\n", stocks[i].name, stocks[i].price);
        }
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    char name[MAX_NAME_LEN];
    float price;
    int choice, i;

    for (i = 0; i < MAX_STOCKS; i++) {
        stocks[i].price = 0.0;
    }

    while (1) {
        printf("\n1. Add Stock\n2. Print Stock Prices\n3. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter stock name: ");
                scanf("%s", name);
                printf("Enter stock price: ");
                scanf("%f", &price);
                addStock(stocks, name, price);
                break;
            case 2:
                printStocks(stocks);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}