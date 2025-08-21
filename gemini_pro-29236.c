//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50
#define MAX_PRICE 10000.00

typedef struct stock {
    char name[MAX_NAME_LEN];
    double price;
    double change;
} stock_t;

stock_t stocks[MAX_STOCKS];
int num_stocks = 0;

void load_stocks() {
    FILE *fp = fopen("stocks.txt", "r");
    if (fp == NULL) {
        perror("Error opening stocks.txt");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *name = strtok(line, ",");
        char *price = strtok(NULL, ",");
        char *change = strtok(NULL, ",");

        if (name == NULL || price == NULL || change == NULL) {
            continue;
        }

        stock_t stock;
        strcpy(stock.name, name);
        stock.price = atof(price);
        stock.change = atof(change);

        stocks[num_stocks++] = stock;
    }

    fclose(fp);
}

void print_stocks() {
    printf("%-50s%-10s%-10s\n", "Name", "Price", "Change");
    printf("-------------------------------------\n");

    for (int i = 0; i < num_stocks; i++) {
        printf("%-50s", stocks[i].name);
        printf("%-10.2f", stocks[i].price);
        printf("%-10.2f%%\n", stocks[i].change);
    }
}

void update_stocks() {
    srand(time(NULL));

    for (int i = 0; i < num_stocks; i++) {
        double change = (double)(rand() % 101) / 100.0;
        if (rand() % 2 == 0) {
            change *= -1.0;
        }

        stocks[i].price += stocks[i].price * change;
        stocks[i].change = change * 100.0;
    }
}

int main() {
    printf("Welcome to the Stock Market Tracker 3000!\n");
    printf("-----------------------------------------\n\n");

    load_stocks();
    print_stocks();

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Update stocks\n");
        printf("2. Print stocks\n");
        printf("3. Exit\n");
        printf("> ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                update_stocks();
                printf("\nStocks updated!\n");
                break;

            case 2:
                print_stocks();
                break;

            case 3:
                printf("\nGoodbye!\n");
                break;

            default:
                printf("\nInvalid choice!\n");
                break;
        }
    } while (choice != 3);

    return 0;
}