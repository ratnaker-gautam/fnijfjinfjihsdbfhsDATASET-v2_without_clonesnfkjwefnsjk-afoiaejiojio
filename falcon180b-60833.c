//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    float price;
    int quantity;
} stock;

void add_stock(stock *stocks, int size, char name[], float price, int quantity) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].price += price;
            stocks[i].quantity += quantity;
            return;
        }
    }
    stocks[size].name[0] = '\0';
    strcat(stocks[size].name, name);
    stocks[size].price = price;
    stocks[size].quantity = quantity;
    size++;
}

void remove_stock(stock *stocks, int size, char name[]) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].name[0] = '\0';
            stocks[i].price = 0;
            stocks[i].quantity = 0;
            return;
        }
    }
}

void display_stocks(stock *stocks, int size) {
    int i;
    for (i = 0; i < size; i++) {
        if (stocks[i].name[0]!= '\0') {
            printf("Name: %s\n", stocks[i].name);
            printf("Price: $%.2f\n", stocks[i].price);
            printf("Quantity: %d\n\n", stocks[i].quantity);
        }
    }
}

int main() {
    stock stocks[100];
    int size = 0;

    add_stock(stocks, size, "AAPL", 100.00, 10);
    add_stock(stocks, size, "MSFT", 50.00, 5);

    display_stocks(stocks, size);

    remove_stock(stocks, size, "AAPL");

    display_stocks(stocks, size);

    return 0;
}