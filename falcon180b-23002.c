//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_STOCKS 50
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 10
#define MAX_PRICE_LENGTH 10
#define MAX_VOLUME_LENGTH 10
#define MAX_DATA_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double price;
    int volume;
    time_t timestamp;
} stock_data;

typedef struct {
    stock_data data[MAX_DATA_LENGTH];
    int current_index;
} stock_history;

stock_history history;

void init_history() {
    history.current_index = 0;
}

void add_stock_data(char* name, char* symbol, double price, int volume) {
    strncpy(history.data[history.current_index].name, name, MAX_NAME_LENGTH);
    strncpy(history.data[history.current_index].symbol, symbol, MAX_SYMBOL_LENGTH);
    history.data[history.current_index].price = price;
    history.data[history.current_index].volume = volume;
    history.data[history.current_index].timestamp = time(NULL);
    history.current_index++;
}

void print_stock_data(int index) {
    printf("Name: %s\n", history.data[index].name);
    printf("Symbol: %s\n", history.data[index].symbol);
    printf("Price: $%.2f\n", history.data[index].price);
    printf("Volume: %d\n", history.data[index].volume);
    printf("Timestamp: %s\n\n", ctime(&history.data[index].timestamp));
}

void print_stock_history() {
    printf("Stock History:\n");
    for (int i = 0; i < history.current_index; i++) {
        print_stock_data(i);
    }
}

int main() {
    init_history();

    add_stock_data("Apple Inc.", "AAPL", 150.25, 1000);
    add_stock_data("Microsoft Corporation", "MSFT", 260.50, 500);
    add_stock_data("Amazon.com Inc.", "AMZN", 3456.78, 200);
    add_stock_data("Alphabet Inc.", "GOOGL", 1920.50, 750);
    add_stock_data("Facebook Inc.", "FB", 279.36, 300);

    print_stock_history();

    return 0;
}