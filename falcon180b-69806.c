//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 100
#define MAX_ORDERS 1000

typedef struct {
    char symbol[10];
    double price;
    int quantity;
} Order;

int num_symbols = 0;
char symbols[MAX_SYMBOLS][10];
int num_orders = 0;
Order orders[MAX_ORDERS];

void add_symbol(char* symbol) {
    strcpy(symbols[num_symbols], symbol);
    num_symbols++;
}

int find_symbol(char* symbol) {
    for (int i = 0; i < num_symbols; i++) {
        if (strcmp(symbols[i], symbol) == 0) {
            return i;
        }
    }
    return -1;
}

void add_order(char* symbol, double price, int quantity) {
    int symbol_index = find_symbol(symbol);
    if (symbol_index == -1) {
        printf("Invalid symbol: %s\n", symbol);
        return;
    }
    for (int i = 0; i < num_orders; i++) {
        if (orders[i].symbol[0] == '\0') {
            strcpy(orders[i].symbol, symbol);
            orders[i].price = price;
            orders[i].quantity = quantity;
            num_orders++;
            return;
        }
    }
    printf("Too many orders for symbol: %s\n", symbol);
}

void print_orders() {
    for (int i = 0; i < num_orders; i++) {
        if (orders[i].symbol[0]!= '\0') {
            printf("Symbol: %s, Price: %.2f, Quantity: %d\n", orders[i].symbol, orders[i].price, orders[i].quantity);
        }
    }
}

int main() {
    add_symbol("AAPL");
    add_symbol("GOOG");
    add_order("AAPL", 100.00, 100);
    add_order("GOOG", 500.00, 50);
    print_orders();
    return 0;
}