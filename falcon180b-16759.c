//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_STOCKS 100
#define MAX_DAYS 365

typedef struct {
    char name[50];
    double price;
} Stock;

Stock stocks[MAX_STOCKS];

void readStocks(FILE *fp) {
    int i = 0;
    while (fscanf(fp, "%s %lf", stocks[i].name, &stocks[i].price) == 2) {
        i++;
        if (i >= MAX_STOCKS) {
            printf("Error: Too many stocks.\n");
            exit(1);
        }
    }
}

void printStocks() {
    int i;
    for (i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].name[0]!= '\0') {
            printf("%s: $%.2f\n", stocks[i].name, stocks[i].price);
        }
    }
}

void updateStockPrices(double percentage) {
    int i;
    for (i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].name[0]!= '\0') {
            stocks[i].price *= (1.0 + (percentage / 100.0));
        }
    }
}

void saveStocks(FILE *fp) {
    int i;
    for (i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].name[0]!= '\0') {
            fprintf(fp, "%s $%.2f\n", stocks[i].name, stocks[i].price);
        }
    }
}

int main() {
    FILE *fp;
    char filename[50];
    int choice, days;
    double percentage;

    printf("Enter the name of the stock file: ");
    scanf("%s", filename);

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    readStocks(fp);
    fclose(fp);

    while (1) {
        printf("\nStock Market Tracker\n");
        printf("1. Print current stock prices\n");
        printf("2. Update stock prices (enter percentage change)\n");
        printf("3. Save changes to file\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printStocks();
                break;
            case 2:
                printf("Enter percentage change: ");
                scanf("%lf", &percentage);
                updateStockPrices(percentage);
                printf("Stock prices updated.\n");
                break;
            case 3:
                printf("Enter number of days to simulate: ");
                scanf("%d", &days);
                simulateDays(days);
                saveStocks("stock_prices.txt");
                printf("Changes saved to file.\n");
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

void simulateDays(int days) {
    int i;
    double change;

    srand(time(NULL));

    for (i = 0; i < days; i++) {
        change = rand() % 11 - 5;
        updateStockPrices(change / 100.0);
        printf("Day %d: Stock prices updated.\n", i + 1);
    }
}