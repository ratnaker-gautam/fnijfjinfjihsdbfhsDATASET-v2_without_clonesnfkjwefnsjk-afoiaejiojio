//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define STOCK_NAME_LENGTH 50

typedef struct {
    char name[STOCK_NAME_LENGTH];
    float price;
    float change;
} Stock;

Stock stocks[MAX_STOCKS];
int stock_count = 0;

void add_stock(const char *name, float price, float change) {
    if (stock_count < MAX_STOCKS) {
        strncpy(stocks[stock_count].name, name, STOCK_NAME_LENGTH);
        stocks[stock_count].price = price;
        stocks[stock_count].change = change;
        stock_count++;
    } else {
        printf("Stock limit reached, cannot add more stocks!\n");
    }
}

void display_stocks() {
    printf("\n--- Stock Market Tracker ---\n");
    printf("Name\t\tPrice\tChange\n");
    printf("------------------------------\n");
    for (int i = 0; i < stock_count; i++) {
        printf("%-15s%.2f\t%.2f%%\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    printf("------------------------------\n");
}

void update_stock(const char *name, float new_price, float new_change) {
    for (int i = 0; i < stock_count; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].price = new_price;
            stocks[i].change = new_change;
            return;
        }
    }
    printf("Stock %s not found!\n", name);
}

void simulate_market_fluctuations() {
    srand(time(NULL));
    for (int i = 0; i < stock_count; i++) {
        float fluctuation = ((rand() % 200) - 100) / 100.0; // Random change between -1 and 1
        stocks[i].price += fluctuation;
        stocks[i].change = (fluctuation / (stocks[i].price - fluctuation)) * 100; // Adjust change percentage
    }
}

int main() {
    add_stock("Apple Inc.", 150.25, 0.50);
    add_stock("Tesla Inc.", 700.10, -1.20);
    add_stock("Google LLC", 2800.75, 2.05);
    add_stock("Amazon.com Inc.", 3300.90, 0.75);
    add_stock("Microsoft Corp.", 295.30, 1.12);
    
    int choice = 0;

    do {
        printf("\nMenu:\n");
        printf("1. Display Stocks\n");
        printf("2. Update Stock\n");
        printf("3. Simulate Market Fluctuation\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                display_stocks();
                break;
            case 2: {
                char name[STOCK_NAME_LENGTH];
                float new_price, new_change;
                printf("Enter stock name to update: ");
                scanf("%s", name);
                printf("Enter new price: ");
                scanf("%f", &new_price);
                printf("Enter new change percentage: ");
                scanf("%f", &new_change);
                update_stock(name, new_price, new_change);
                break;
            }
            case 3:
                simulate_market_fluctuations();
                printf("Market fluctuations simulated!\n");
                break;
            case 4:
                printf("Exiting program. Thank you for using the Stock Market Tracker!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    } while (choice != 4);
    
    return 0;
}