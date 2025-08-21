//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    int quantity;
} Stock;

void initStock(Stock* stock) {
    stock->price = 0;
    stock->quantity = 0;
    for(int i=0; i<MAX_NAME_LEN; i++) {
        stock->name[i] = '\0';
    }
}

void printStock(Stock stock) {
    printf("Name: %s\n", stock.name);
    printf("Price: $%.2f\n", stock.price);
    printf("Quantity: %d\n\n", stock.quantity);
}

int main() {
    Stock stocks[MAX_STOCKS];
    int numStocks = 0;

    srand(time(NULL));

    initStock(&stocks[numStocks]);
    strcpy(stocks[numStocks].name, "Apple");
    stocks[numStocks].price = rand() % 1000;
    stocks[numStocks].quantity = rand() % 100;
    numStocks++;

    initStock(&stocks[numStocks]);
    strcpy(stocks[numStocks].name, "Microsoft");
    stocks[numStocks].price = rand() % 1000;
    stocks[numStocks].quantity = rand() % 100;
    numStocks++;

    initStock(&stocks[numStocks]);
    strcpy(stocks[numStocks].name, "Google");
    stocks[numStocks].price = rand() % 1000;
    stocks[numStocks].quantity = rand() % 100;
    numStocks++;

    while(1) {
        system("clear");
        printf("Stock Market Tracker\n");
        for(int i=0; i<numStocks; i++) {
            printStock(stocks[i]);
        }
        printf("\nPress any key to continue...\n");
        getchar();
    }

    return 0;
}