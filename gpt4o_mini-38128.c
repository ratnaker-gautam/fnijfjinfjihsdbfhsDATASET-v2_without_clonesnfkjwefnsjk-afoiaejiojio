//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float current_price;
    unsigned int quantity;
} Stock;

Stock stocks[MAX_STOCKS];
int stock_count = 0;

void add_stock(const char *name, float price) {
    if (stock_count < MAX_STOCKS) {
        strcpy(stocks[stock_count].name, name);
        stocks[stock_count].current_price = price;
        stocks[stock_count].quantity = 0;
        stock_count++;
        printf("Added new stock: %s at price: %.2f\n", name, price);
    } else {
        printf("Maximum stock limit reached.\n");
    }
}

void update_stock_price(const char *name, float price) {
    for (int i = 0; i < stock_count; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].current_price = price;
            printf("Updated stock: %s to new price: %.2f\n", name, price);
            return;
        }
    }
    printf("Stock %s not found.\n", name);
}

void buy_stock(const char *name, unsigned int quantity) {
    for (int i = 0; i < stock_count; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].quantity += quantity;
            printf("Bought %u shares of %s at price: %.2f\n", quantity, name, stocks[i].current_price);
            return;
        }
    }
    printf("Stock %s not found.\n", name);
}

void view_stocks() {
    printf("\nCurrent Stocks:\n");
    printf("--------------------------------------------------\n");
    printf("%-20s %-10s %-10s\n", "Stock Name", "Price", "Quantity");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < stock_count; i++) {
        printf("%-20s $%-9.2f %-10u\n", stocks[i].name, stocks[i].current_price, stocks[i].quantity);
    }
    printf("--------------------------------------------------\n");
}

void show_menu() {
    printf("\nStock Market Tracker Menu:\n");
    printf("1. Add Stock\n");
    printf("2. Update Stock Price\n");
    printf("3. Buy Stock\n");
    printf("4. View Stocks\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    int option;
    char name[MAX_NAME_LENGTH];
    float price;
    unsigned int quantity;

    // Prepopulate some stocks
    add_stock("Apple", 150.00);
    add_stock("Google", 2800.00);
    add_stock("Amazon", 3200.00);

    while (1) {
        show_menu();
        scanf("%d", &option);

        switch (option) {
            case 1:
                printf("Enter stock name: ");
                scanf("%s", name);
                printf("Enter stock price: ");
                scanf("%f", &price);
                add_stock(name, price);
                break;
            case 2:
                printf("Enter stock name: ");
                scanf("%s", name);
                printf("Enter new price: ");
                scanf("%f", &price);
                update_stock_price(name, price);
                break;
            case 3:
                printf("Enter stock name: ");
                scanf("%s", name);
                printf("Enter quantity to buy: ");
                scanf("%u", &quantity);
                buy_stock(name, quantity);
                break;
            case 4:
                view_stocks();
                break;
            case 5:
                printf("Exiting. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}