//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_SYMBOLS 100
#define MAX_HISTORY 1000
#define MAX_ORDERS 100

typedef struct {
    char symbol[10];
    double price;
    int quantity;
} Order;

typedef struct {
    char symbol[10];
    time_t timestamp;
    double price;
} History;

Order orders[MAX_ORDERS];
History history[MAX_HISTORY];
int num_orders = 0;
int num_history = 0;

void add_order(char* symbol, double price, int quantity) {
    if (num_orders >= MAX_ORDERS) {
        printf("Error: Too many orders\n");
        return;
    }

    strcpy(orders[num_orders].symbol, symbol);
    orders[num_orders].price = price;
    orders[num_orders].quantity = quantity;
    num_orders++;
}

void add_history(char* symbol, double price) {
    if (num_history >= MAX_HISTORY) {
        printf("Error: Too much history\n");
        return;
    }

    strcpy(history[num_history].symbol, symbol);
    history[num_history].timestamp = time(NULL);
    history[num_history].price = price;
    num_history++;
}

void print_orders() {
    printf("Orders:\n");
    for (int i = 0; i < num_orders; i++) {
        printf("%s %.2f %d\n", orders[i].symbol, orders[i].price, orders[i].quantity);
    }
}

void print_history() {
    printf("History:\n");
    for (int i = 0; i < num_history; i++) {
        printf("%s %.2f %ld\n", history[i].symbol, history[i].price, history[i].timestamp);
    }
}

int main() {
    add_order("AAPL", 150.00, 100);
    add_order("GOOG", 1200.00, 50);
    add_history("AAPL", 150.00);
    add_history("GOOG", 1200.00);

    print_orders();
    print_history();

    return 0;
}