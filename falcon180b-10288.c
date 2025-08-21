//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STOCKS 100
#define MAX_SYMBOLS 10
#define MAX_ORDERS 100

typedef struct {
    char symbol[MAX_SYMBOLS];
    int quantity;
    double price;
} Order;

typedef struct {
    char name[MAX_SYMBOLS];
    double price;
} Stock;

Stock stocks[MAX_STOCKS];
Order orders[MAX_ORDERS];
int num_stocks = 0;
int num_orders = 0;

void add_stock(char* name, double price) {
    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    num_stocks++;
}

void add_order(char* symbol, int quantity, double price) {
    strcpy(orders[num_orders].symbol, symbol);
    orders[num_orders].quantity = quantity;
    orders[num_orders].price = price;
    num_orders++;
}

int main() {
    add_stock("AAPL", 150.0);
    add_stock("GOOG", 1200.0);
    add_stock("MSFT", 100.0);

    add_order("AAPL", 10, 145.0);
    add_order("GOOG", 5, 1180.0);

    int i, j;
    for(i=0; i<num_stocks; i++) {
        printf("Stock %d: %s $%.2f\n", i+1, stocks[i].name, stocks[i].price);
    }

    for(i=0; i<num_orders; i++) {
        printf("Order %d: %s %d shares at $%.2f\n", i+1, orders[i].symbol, orders[i].quantity, orders[i].price);
    }

    return 0;
}