//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_STOCKS 20
#define MAX_NAME_LENGTH 20
#define MAX_HISTORY_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
    int history_length;
    double history[MAX_HISTORY_LENGTH];
} Stock;

void init_stock(Stock* s, char* name, double price) {
    strncpy(s->name, name, MAX_NAME_LENGTH);
    s->price = price;
    s->history_length = 0;
}

void add_history(Stock* s, double price) {
    if (s->history_length >= MAX_HISTORY_LENGTH) {
        return;
    }
    s->history[s->history_length++] = price;
}

void print_stock(Stock* s) {
    printf("Name: %s\n", s->name);
    printf("Price: $%.2f\n", s->price);
    printf("History:\n");
    for (int i = 0; i < s->history_length; i++) {
        printf("%.2f\n", s->history[i]);
    }
}

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    init_stock(&stocks[num_stocks++], "AAPL", 150.00);
    init_stock(&stocks[num_stocks++], "GOOG", 1000.00);
    init_stock(&stocks[num_stocks++], "MSFT", 200.00);

    int choice;
    while (1) {
        printf("1. Add stock\n");
        printf("2. Remove stock\n");
        printf("3. Print stock info\n");
        printf("4. Print all stock info\n");
        printf("5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            if (num_stocks >= MAX_STOCKS) {
                printf("Max number of stocks reached.\n");
                break;
            }
            char name[MAX_NAME_LENGTH];
            printf("Enter stock name: ");
            scanf("%s", name);
            double price;
            printf("Enter stock price: $");
            scanf("%lf", &price);
            init_stock(&stocks[num_stocks++], name, price);
            break;
        case 2:
            if (num_stocks == 0) {
                printf("No stocks to remove.\n");
                break;
            }
            printf("Enter stock index to remove: ");
            scanf("%d", &choice);
            if (choice >= 0 && choice < num_stocks) {
                num_stocks--;
                for (int i = choice; i < num_stocks; i++) {
                    stocks[i] = stocks[i+1];
                }
            }
            break;
        case 3:
            printf("Enter stock index: ");
            scanf("%d", &choice);
            if (choice >= 0 && choice < num_stocks) {
                print_stock(&stocks[choice]);
            }
            break;
        case 4:
            for (int i = 0; i < num_stocks; i++) {
                print_stock(&stocks[i]);
            }
            break;
        case 5:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}