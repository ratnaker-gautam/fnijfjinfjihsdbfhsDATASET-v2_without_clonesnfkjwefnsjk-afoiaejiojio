//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SYMBOLS 100
#define MAX_PRICES 1000
#define MAX_ORDERS 100

typedef struct {
    char symbol[10];
    double price;
} Stock;

typedef struct {
    char symbol[10];
    int quantity;
    double price;
} Order;

Stock stocks[MAX_SYMBOLS];
Order orders[MAX_ORDERS];
int num_stocks = 0;
int num_orders = 0;

void add_stock(char* symbol, double price) {
    strcpy(stocks[num_stocks].symbol, symbol);
    stocks[num_stocks].price = price;
    num_stocks++;
}

int find_stock(char* symbol) {
    for (int i = 0; i < num_stocks; i++) {
        if (strcmp(stocks[i].symbol, symbol) == 0) {
            return i;
        }
    }
    return -1;
}

void add_order(char* symbol, int quantity, double price) {
    int stock_index = find_stock(symbol);
    if (stock_index == -1) {
        printf("Stock not found: %s\n", symbol);
        return;
    }
    strcpy(orders[num_orders].symbol, symbol);
    orders[num_orders].quantity = quantity;
    orders[num_orders].price = price;
    num_orders++;
}

void execute_orders() {
    for (int i = 0; i < num_orders; i++) {
        int stock_index = find_stock(orders[i].symbol);
        if (stock_index == -1) {
            printf("Stock not found: %s\n", orders[i].symbol);
            continue;
        }
        if (orders[i].price >= stocks[stock_index].price) {
            stocks[stock_index].price -= orders[i].price;
            printf("Order executed: %s @ $%.2f\n", orders[i].symbol, orders[i].price);
        } else {
            printf("Order failed: %s @ $%.2f\n", orders[i].symbol, orders[i].price);
        }
    }
}

int main() {
    add_stock("AAPL", 150.00);
    add_stock("MSFT", 100.00);
    add_stock("GOOG", 1000.00);

    add_order("AAPL", 10, 140.00);
    add_order("MSFT", 20, 95.00);

    execute_orders();

    return 0;
}