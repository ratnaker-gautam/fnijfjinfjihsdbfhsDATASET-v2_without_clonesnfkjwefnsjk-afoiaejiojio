//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: synchronous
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
    float price;
} Order;

typedef struct {
    char name[MAX_SYMBOLS];
    float price;
    int volume;
} Stock;

Stock stocks[MAX_STOCKS];
Order orders[MAX_ORDERS];
int num_stocks = 0;
int num_orders = 0;

void add_stock(char* name, float price, int volume) {
    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    stocks[num_stocks].volume = volume;
    num_stocks++;
}

void add_order(char* symbol, int quantity, float price) {
    strcpy(orders[num_orders].symbol, symbol);
    orders[num_orders].quantity = quantity;
    orders[num_orders].price = price;
    num_orders++;
}

void execute_orders() {
    for (int i = 0; i < num_orders; i++) {
        int index = -1;
        for (int j = 0; j < num_stocks; j++) {
            if (strcmp(stocks[j].name, orders[i].symbol) == 0) {
                index = j;
                break;
            }
        }

        if (index!= -1) {
            if (orders[i].quantity <= stocks[index].volume) {
                stocks[index].volume -= orders[i].quantity;
                printf("Order executed: %d shares of %s bought at $%.2f per share\n", orders[i].quantity, orders[i].symbol, orders[i].price);
            } else {
                printf("Insufficient volume to fill order for %s\n", orders[i].symbol);
            }
        } else {
            printf("No stock found with symbol %s\n", orders[i].symbol);
        }
    }
}

int main() {
    add_stock("AAPL", 150.00, 1000000);
    add_stock("MSFT", 100.00, 500000);
    add_order("AAPL", 100, 145.00);
    add_order("MSFT", 200, 95.00);
    execute_orders();

    return 0;
}