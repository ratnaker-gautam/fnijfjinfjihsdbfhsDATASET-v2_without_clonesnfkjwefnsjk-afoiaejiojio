//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int quantity;
} Stock;

void addStock(Stock stocks[], int size, char name[], double price, int quantity) {
    if (size >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }
    strcpy(stocks[size].name, name);
    stocks[size].price = price;
    stocks[size].quantity = quantity;
    size++;
}

void displayStocks(Stock stocks[], int size) {
    printf("Name\tPrice\tQuantity\n");
    for (int i = 0; i < size; i++) {
        printf("%s\t%.2f\t%d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

void buyStock(Stock stocks[], int size, char name[], int quantity) {
    for (int i = 0; i < size; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            if (quantity > stocks[i].quantity) {
                printf("Error: Not enough stock available.\n");
                return;
            }
            stocks[i].quantity -= quantity;
            printf("%s bought successfully.\n", name);
            return;
        }
    }
    printf("Error: Stock not found.\n");
}

void sellStock(Stock stocks[], int size, char name[], int quantity) {
    for (int i = 0; i < size; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            if (quantity > stocks[i].quantity) {
                printf("Error: Not enough stock available.\n");
                return;
            }
            stocks[i].quantity += quantity;
            printf("%s sold successfully.\n", name);
            return;
        }
    }
    printf("Error: Stock not found.\n");
}

int main() {
    Stock stocks[MAX_STOCKS];
    int size = 0;

    addStock(stocks, size, "Apple", 150.00, 1000);
    addStock(stocks, size, "Google", 1000.00, 500);
    addStock(stocks, size, "Microsoft", 200.00, 2000);

    displayStocks(stocks, size);

    buyStock(stocks, size, "Apple", 200);
    sellStock(stocks, size, "Google", 100);

    displayStocks(stocks, size);

    return 0;
}