//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 50
#define MAX_NAME_SIZE 100
#define MAX_SYMBOL_SIZE 10

typedef struct {
    char name[MAX_NAME_SIZE];
    char symbol[MAX_SYMBOL_SIZE];
    double price;
    int quantity;
} Stock;

void initializeStocks(Stock stocks[]) {
    for (int i = 0; i < MAX_STOCKS; i++) {
        strcpy(stocks[i].name, "Uninitialized");
        strcpy(stocks[i].symbol, "UNI");
        stocks[i].price = 0.0;
        stocks[i].quantity = 0;
    }
}

void displayMenu() {
    printf("\n");
    printf("----- Stock Market Tracker -----\n");
    printf("1. Buy Stock\n");
    printf("2. Sell Stock\n");
    printf("3. View Portfolio\n");
    printf("4. Exit\n");
    printf("\n");
}

int main() {
    Stock stocks[MAX_STOCKS];
    initializeStocks(stocks);
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the name of the stock: ");
                scanf("%s", stocks[0].name);
                printf("Enter the symbol of the stock: ");
                scanf("%s", stocks[0].symbol);
                printf("Enter the price of the stock: ");
                scanf("%lf", &stocks[0].price);
                printf("Enter the quantity of the stock: ");
                scanf("%d", &stocks[0].quantity);
                break;
            case 2:
                printf("Enter the symbol of the stock to sell: ");
                scanf("%s", stocks[0].symbol);
                printf("You have sold %d shares of %s at $%.2lf per share.\n", stocks[0].quantity, stocks[0].symbol, stocks[0].price);
                stocks[0].quantity = 0;
                break;
            case 3:
                printf("Your Portfolio:\n");
                for (int i = 0; i < MAX_STOCKS; i++) {
                    if (strcmp(stocks[i].symbol, "UNI")!= 0) {
                        printf("%s - %s (%d shares) - $%.2lf per share\n", stocks[i].name, stocks[i].symbol, stocks[i].quantity, stocks[i].price);
                    }
                }
                break;
            case 4:
                printf("Thank you for using the Stock Market Tracker!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}