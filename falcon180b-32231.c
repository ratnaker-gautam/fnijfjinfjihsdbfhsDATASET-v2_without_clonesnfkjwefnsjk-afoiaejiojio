//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int quantity;
} stock_t;

stock_t stocks[MAX_STOCKS];

int main() {
    int choice, i;
    char input[100];

    system("clear");
    printf("Welcome to the Stock Market Tracker\n");

    for (i = 0; i < MAX_STOCKS; i++) {
        stocks[i].price = 0;
        stocks[i].quantity = 0;
        strcpy(stocks[i].name, "");
    }

    while (1) {
        system("clear");
        printf("1. Add Stock\n");
        printf("2. Remove Stock\n");
        printf("3. Update Stock Price\n");
        printf("4. Update Stock Quantity\n");
        printf("5. View Stock Portfolio\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the name of the stock: ");
                scanf("%s", input);
                for (i = 0; i < MAX_STOCKS; i++) {
                    if (strcmp(stocks[i].name, "") == 0) {
                        strcpy(stocks[i].name, input);
                        printf("Stock added successfully\n");
                        break;
                    }
                }
                break;
            case 2:
                printf("Enter the name of the stock to remove: ");
                scanf("%s", input);
                for (i = 0; i < MAX_STOCKS; i++) {
                    if (strcmp(stocks[i].name, input) == 0) {
                        strcpy(stocks[i].name, "");
                        printf("Stock removed successfully\n");
                        break;
                    }
                }
                break;
            case 3:
                printf("Enter the name of the stock to update: ");
                scanf("%s", input);
                for (i = 0; i < MAX_STOCKS; i++) {
                    if (strcmp(stocks[i].name, input) == 0) {
                        printf("Enter the new price: ");
                        scanf("%lf", &stocks[i].price);
                        printf("Price updated successfully\n");
                        break;
                    }
                }
                break;
            case 4:
                printf("Enter the name of the stock to update: ");
                scanf("%s", input);
                for (i = 0; i < MAX_STOCKS; i++) {
                    if (strcmp(stocks[i].name, input) == 0) {
                        printf("Enter the new quantity: ");
                        scanf("%d", &stocks[i].quantity);
                        printf("Quantity updated successfully\n");
                        break;
                    }
                }
                break;
            case 5:
                system("clear");
                printf("Stock Portfolio\n");
                for (i = 0; i < MAX_STOCKS; i++) {
                    if (strcmp(stocks[i].name, "")!= 0) {
                        printf("%-20s $%.2f %d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
                    }
                }
                break;
            case 6:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}