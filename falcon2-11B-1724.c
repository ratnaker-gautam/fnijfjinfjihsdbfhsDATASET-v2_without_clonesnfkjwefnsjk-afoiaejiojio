//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCK 1000
#define MAX_STOCK_NAME_LENGTH 50
#define MAX_STOCK_PRICE_LENGTH 20

typedef struct stock_s {
    char name[MAX_STOCK_NAME_LENGTH];
    double price;
} stock;

typedef struct medical_store_s {
    stock stocks[MAX_STOCK];
    int num_stocks;
} medical_store;

int main() {
    medical_store store;
    store.num_stocks = 0;

    printf("Welcome to the Medical Store Management System!\n");
    printf("Enter the name of the stock: ");
    fgets(store.stocks[store.num_stocks].name, MAX_STOCK_NAME_LENGTH, stdin);
    printf("Enter the price of the stock: ");
    scanf("%lf", &store.stocks[store.num_stocks].price);
    store.num_stocks++;

    while (1) {
        printf("1. Add a new stock\n");
        printf("2. View all stocks\n");
        printf("3. Update the price of a stock\n");
        printf("4. Delete a stock\n");
        printf("5. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the name of the stock: ");
                fgets(store.stocks[store.num_stocks].name, MAX_STOCK_NAME_LENGTH, stdin);
                printf("Enter the price of the stock: ");
                scanf("%lf", &store.stocks[store.num_stocks].price);
                store.num_stocks++;
                break;
            case 2:
                printf("Stock Name: ");
                for (int i = 0; i < store.num_stocks; i++) {
                    printf("%s\n", store.stocks[i].name);
                }
                break;
            case 3:
                printf("Enter the name of the stock to update: ");
                fgets(store.stocks[store.num_stocks].name, MAX_STOCK_NAME_LENGTH, stdin);
                printf("Enter the new price of the stock: ");
                scanf("%lf", &store.stocks[store.num_stocks].price);
                break;
            case 4:
                printf("Enter the name of the stock to delete: ");
                fgets(store.stocks[store.num_stocks].name, MAX_STOCK_NAME_LENGTH, stdin);
                int index = 0;
                for (int i = 0; i < store.num_stocks; i++) {
                    if (strcmp(store.stocks[i].name, store.stocks[store.num_stocks].name) == 0) {
                        index = i;
                        break;
                    }
                }
                store.stocks[index] = store.stocks[store.num_stocks - 1];
                store.num_stocks--;
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}