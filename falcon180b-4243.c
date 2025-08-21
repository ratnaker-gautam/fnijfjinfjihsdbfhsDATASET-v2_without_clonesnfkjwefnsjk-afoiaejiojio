//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STOCKS 10
#define MAX_HISTORY 100

typedef struct stock {
    char name[20];
    double price;
    int history[MAX_HISTORY];
    int history_index;
} Stock;

void initialize_stock(Stock* stock) {
    strcpy(stock->name, "N/A");
    stock->price = 0;
    for (int i = 0; i < MAX_HISTORY; i++) {
        stock->history[i] = 0;
    }
    stock->history_index = 0;
}

void add_history(Stock* stock, int history_value) {
    if (stock->history_index >= MAX_HISTORY) {
        stock->history_index = 0;
    }
    stock->history[stock->history_index++] = history_value;
}

void print_history(Stock* stock) {
    printf("History of %s:\n", stock->name);
    for (int i = 0; i < stock->history_index; i++) {
        printf("%d ", stock->history[i]);
    }
    printf("\n");
}

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    srand(time(NULL));

    while (num_stocks < MAX_STOCKS) {
        char name[20];
        sprintf(name, "Stock %d", num_stocks + 1);
        initialize_stock(&stocks[num_stocks]);
        strcpy(stocks[num_stocks].name, name);
        num_stocks++;
    }

    int choice;
    do {
        printf("1. Buy stock\n2. Sell stock\n3. View stock history\n4. Exit\n");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 3) {
            printf("Enter stock number: ");
            scanf("%d", &choice);
            choice--;
        }

        switch (choice) {
            case 1:
                printf("Enter price to buy stock: ");
                scanf("%lf", &stocks[choice].price);
                break;
            case 2:
                printf("Enter price to sell stock: ");
                scanf("%lf", &stocks[choice].price);
                break;
            case 3:
                print_history(&stocks[choice]);
                break;
        }
    } while (choice!= 4);

    return 0;
}