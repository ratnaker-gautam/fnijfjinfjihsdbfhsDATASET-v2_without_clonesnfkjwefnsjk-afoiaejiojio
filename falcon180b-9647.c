//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100

struct stock {
    char name[20];
    float price;
    int quantity;
};

void add_stock(struct stock *stocks, int count, char *name, float price, int quantity) {
    if (count >= MAX_STOCKS) {
        printf("Error: Maximum number of stocks reached.\n");
        return;
    }

    strcpy(stocks[count].name, name);
    stocks[count].price = price;
    stocks[count].quantity = quantity;

    printf("Stock added successfully!\n");
}

void update_stock(struct stock *stocks, int count, int index, char *name, float price, int quantity) {
    if (index < 0 || index >= count) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    strcpy(stocks[index].name, name);
    stocks[index].price = price;
    stocks[index].quantity = quantity;

    printf("Stock updated successfully!\n");
}

void remove_stock(struct stock *stocks, int count, int index) {
    if (index < 0 || index >= count) {
        printf("Error: Invalid stock index.\n");
        return;
    }

    for (int i = index; i < count - 1; i++) {
        strcpy(stocks[i].name, stocks[i + 1].name);
        stocks[i].price = stocks[i + 1].price;
        stocks[i].quantity = stocks[i + 1].quantity;
    }

    count--;

    printf("Stock removed successfully!\n");
}

void display_stocks(struct stock *stocks, int count) {
    printf("Stock Name\tPrice\tQuantity\n");

    for (int i = 0; i < count; i++) {
        printf("%s\t%.2f\t%d\n", stocks[i].name, stocks[i].price, stocks[i].quantity);
    }
}

int main() {
    struct stock stocks[MAX_STOCKS];
    int count = 0;

    add_stock(stocks, count, "Apple", 150.00, 1000);
    add_stock(stocks, count, "Google", 2000.00, 500);
    add_stock(stocks, count, "Microsoft", 300.00, 200);

    display_stocks(stocks, count);

    update_stock(stocks, count, 0, "Apple", 175.00, 800);

    display_stocks(stocks, count);

    remove_stock(stocks, count, 2);

    display_stocks(stocks, count);

    return 0;
}