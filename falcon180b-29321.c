//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SYMBOLS 100
#define MAX_ORDERS 1000
#define MAX_ORDER_ITEMS 100

typedef struct {
    char symbol[10];
    double price;
    int quantity;
} OrderItem;

typedef struct {
    int numItems;
    OrderItem items[MAX_ORDER_ITEMS];
} Order;

typedef struct {
    char symbol[10];
    double price;
} Symbol;

int numSymbols = 0;
Symbol symbols[MAX_SYMBOLS];

int numOrders = 0;
Order orders[MAX_ORDERS];

void addSymbol(char* symbol, double price) {
    strcpy(symbols[numSymbols].symbol, symbol);
    symbols[numSymbols].price = price;
    numSymbols++;
}

int getSymbolIndex(char* symbol) {
    for (int i = 0; i < numSymbols; i++) {
        if (strcmp(symbols[i].symbol, symbol) == 0) {
            return i;
        }
    }
    return -1;
}

void addOrder(char* symbol, int quantity, double price) {
    int symbolIndex = getSymbolIndex(symbol);
    if (symbolIndex == -1) {
        printf("Symbol '%s' not found\n", symbol);
        return;
    }
    OrderItem item;
    strcpy(item.symbol, symbol);
    item.price = price;
    item.quantity = quantity;
    orders[numOrders].numItems = 1;
    orders[numOrders].items[0] = item;
    numOrders++;
}

void executeOrders() {
    for (int i = 0; i < numOrders; i++) {
        Order* order = &orders[i];
        Symbol* symbol = &symbols[getSymbolIndex(order->items[0].symbol)];
        if (symbol->price <= order->items[0].price) {
            printf("Order for %d shares of %s executed at $%.2f\n",
                   order->items[0].quantity,
                   symbol->symbol,
                   order->items[0].price);
        } else {
            printf("Order for %d shares of %s not executed (current price: $%.2f)\n",
                   order->items[0].quantity,
                   symbol->symbol,
                   symbol->price);
        }
    }
}

int main() {
    addSymbol("AAPL", 150.00);
    addSymbol("MSFT", 100.00);
    addOrder("AAPL", 100, 145.00);
    addOrder("MSFT", 50, 95.00);
    executeOrders();
    return 0;
}