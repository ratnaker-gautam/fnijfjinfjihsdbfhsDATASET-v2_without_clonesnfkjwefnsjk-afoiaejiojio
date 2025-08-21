//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX 10

struct stock {
    char name[20];
    float price;
    int quantity;
};

void addStock(struct stock stocks[], int *size) {
    printf("\nEnter stock name: ");
    scanf("%s", stocks[*size].name);
    printf("Enter stock price: ");
    scanf("%f", &stocks[*size].price);
    printf("Enter stock quantity: ");
    scanf("%d", &stocks[*size].quantity);
    (*size)++;
}

void displayStocks(struct stock stocks[], int size) {
    printf("\nStock Details:\n");
    for(int i=0; i<size; i++) {
        printf("%s %f %d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

void buyStock(struct stock stocks[], int *size, char name[20]) {
    int found = 0;
    for(int i=0; i<*size; i++) {
        if(strcmp(stocks[i].name, name) == 0) {
            printf("\nEnter quantity to buy: ");
            scanf("%d", &stocks[i].quantity);
            found = 1;
            break;
        }
    }
    if(found == 0) {
        printf("\nStock not found!");
    }
}

void sellStock(struct stock stocks[], int *size, char name[20]) {
    int found = 0;
    for(int i=0; i<*size; i++) {
        if(strcmp(stocks[i].name, name) == 0) {
            printf("\nEnter quantity to sell: ");
            scanf("%d", &stocks[i].quantity);
            found = 1;
            break;
        }
    }
    if(found == 0) {
        printf("\nStock not found!");
    }
}

void updatePrice(struct stock stocks[], int size) {
    time_t now = time(0);
    struct tm *t = localtime(&now);
    int hour = t->tm_hour;

    if(hour >= 9 && hour < 16) {
        for(int i=0; i<size; i++) {
            stocks[i].price += 0.5;
        }
    }
}

int main() {
    struct stock stocks[MAX];
    int size = 0;

    printf("\nWelcome to the Stock Market Tracker!");

    while(1) {
        printf("\n1. Add Stock\n2. Display Stocks\n3. Buy Stock\n4. Sell Stock\n5. Update Prices\n6. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addStock(stocks, &size);
                break;
            case 2:
                displayStocks(stocks, size);
                break;
            case 3:
                char name[20];
                printf("\nEnter stock name: ");
                scanf("%s", name);
                buyStock(stocks, &size, name);
                break;
            case 4:
                char name1[20];
                printf("\nEnter stock name: ");
                scanf("%s", name1);
                sellStock(stocks, &size, name1);
                break;
            case 5:
                updatePrice(stocks, size);
                printf("\nPrices updated!");
                break;
            case 6:
                exit(0);
            default:
                printf("\nInvalid choice!");
        }
    }

    return 0;
}