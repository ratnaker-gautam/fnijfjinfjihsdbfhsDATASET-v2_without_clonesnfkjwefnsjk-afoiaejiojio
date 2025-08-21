//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// I know you are not a fan of global variables, but
// please bear with me for this example
static char *stock_names[] = {"AAPL", "GOOG", "FB", "AMZN", "MSFT"};
static float stock_prices[] = {145.69, 1005.65, 256.29, 1801.87, 260.66};
static int num_stocks = 5;

void display_stocks() {
    printf("** Gratitude Stock Tracker **\n");
    printf("------------------------------\n");
    printf("Stock\t\tPrice\n");
    printf("------------------------------\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t\t%.2f\n", stock_names[i], stock_prices[i]);
    }
    printf("------------------------------\n");
}

void update_stock_price(char *stock_name, float new_price) {
    int stock_index = -1;
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stock_names[i], stock_name) == 0) {
            stock_index = i;
            break;
        }
    }

    if (stock_index != -1) {
        stock_prices[stock_index] = new_price;
    } else {
        printf("Stock not found!\n");
    }
}

void main() {
    display_stocks();

    char choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Update stock price\n");
        printf("2. Exit\n");
        printf("Enter your choice (1/2): ");
        scanf(" %c", &choice);

        switch (choice) {
            case '1':
                char stock_name[10];
                float new_price;
                printf("Enter stock name: ");
                scanf("%s", stock_name);
                printf("Enter new price: ");
                scanf("%f", &new_price);
                update_stock_price(stock_name, new_price);
                display_stocks();
                break;
            case '2':
                printf("Thank you for using our stock tracker!\n");
                break;
            default:
                printf("Invalid choice. Please enter 1 or 2.\n");
        }
    } while (choice != '2');
}