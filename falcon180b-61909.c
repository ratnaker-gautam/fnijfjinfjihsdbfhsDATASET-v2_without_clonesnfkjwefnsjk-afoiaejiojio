//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_STOCKS 5
#define NUM_DAYS 30

struct stock {
    char name[20];
    float price;
};

void generate_random_data(struct stock *stocks, int num_stocks) {
    srand(time(NULL));
    for (int i = 0; i < num_stocks; i++) {
        stocks[i].price = rand() % 100;
        sprintf(stocks[i].name, "Stock %d", i + 1);
    }
}

void print_header(char *header) {
    printf("%s\n", header);
    for (int i = 0; i < strlen(header); i++) {
        printf("-");
    }
    printf("\n");
}

void print_stock_data(struct stock *stocks, int num_stocks) {
    print_header("Stock Data");
    printf("Name\tPrice\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s\t%.2f\n", stocks[i].name, stocks[i].price);
    }
}

void print_change_data(struct stock *stocks, int num_stocks, float change_percentage) {
    print_header("Change Data");
    printf("Name\tChange (%)\n");
    for (int i = 0; i < num_stocks; i++) {
        float price_change = stocks[i].price * change_percentage / 100;
        printf("%s\t%.2f\n", stocks[i].name, price_change);
    }
}

int main() {
    struct stock stocks[NUM_STOCKS];

    generate_random_data(stocks, NUM_STOCKS);

    int choice;
    do {
        system("clear");
        printf("Stock Market Tracker\n");
        printf("1. View Current Stock Data\n");
        printf("2. View Change in Stock Prices\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            print_stock_data(stocks, NUM_STOCKS);
            break;
        case 2:
            float change_percentage;
            printf("Enter percentage change: ");
            scanf("%f", &change_percentage);
            print_change_data(stocks, NUM_STOCKS, change_percentage);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}