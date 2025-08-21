//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int quantity;
} Stock;

void init_stock(Stock *s, char *name, double price, int quantity) {
    strncpy(s->name, name, MAX_NAME_LEN);
    s->price = price;
    s->quantity = quantity;
}

void print_stock(Stock s) {
    printf("Name: %s\n", s.name);
    printf("Price: $%.2f\n", s.price);
    printf("Quantity: %d\n", s.quantity);
    printf("\n");
}

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    init_stock(&stocks[num_stocks], "AAPL", 150.00, 100);
    num_stocks++;
    init_stock(&stocks[num_stocks], "MSFT", 200.00, 50);
    num_stocks++;
    init_stock(&stocks[num_stocks], "GOOG", 1000.00, 25);
    num_stocks++;

    printf("Initial Portfolio:\n");
    for (int i = 0; i < num_stocks; i++) {
        print_stock(stocks[i]);
    }

    double total_value = 0.0;
    for (int i = 0; i < num_stocks; i++) {
        total_value += stocks[i].price * stocks[i].quantity;
    }
    printf("\nTotal Portfolio Value: $%.2f\n", total_value);

    return 0;
}