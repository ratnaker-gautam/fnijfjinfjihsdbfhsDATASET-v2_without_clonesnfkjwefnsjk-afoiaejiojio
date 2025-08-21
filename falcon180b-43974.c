//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SYMBOLS 100
#define MAX_HISTORY_SIZE 1000
#define MAX_NAME_LENGTH 50
#define MAX_PRICE_DIGITS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
} Symbol;

typedef struct {
    int size;
    Symbol history[MAX_HISTORY_SIZE];
} History;

void init_history(History* history) {
    history->size = 0;
}

void add_symbol(History* history, const char* name, double price) {
    if (history->size >= MAX_HISTORY_SIZE) {
        printf("Error: History is full.\n");
        return;
    }

    Symbol symbol;
    strncpy(symbol.name, name, MAX_NAME_LENGTH);
    symbol.price = price;

    history->history[history->size++] = symbol;
}

void print_history(const History* history) {
    printf("Symbol\tPrice\n");

    for (int i = 0; i < history->size; i++) {
        printf("%s\t%.*f\n", history->history[i].name, MAX_PRICE_DIGITS, history->history[i].price);
    }
}

int main() {
    History history;
    init_history(&history);

    add_symbol(&history, "AAPL", 150.23);
    add_symbol(&history, "MSFT", 258.56);
    add_symbol(&history, "GOOG", 1997.56);

    print_history(&history);

    return 0;
}