//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SYMBOLS 100
#define MAX_HISTORY 1000

struct symbol {
    char name[20];
    double price;
    char history[MAX_HISTORY][100];
};

void add_symbol(struct symbol *symbols, int count, char *name, double price) {
    strcpy(symbols[count].name, name);
    symbols[count].price = price;
    strcpy(symbols[count].history[0], "Added");
    count++;
}

void update_price(struct symbol *symbols, int count, char *name, double price) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(symbols[i].name, name) == 0) {
            symbols[i].price = price;
            strcpy(symbols[i].history[0], "Updated");
            break;
        }
    }
}

void print_symbols(struct symbol *symbols, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("Symbol: %s\n", symbols[i].name);
        printf("Price: $%.2f\n", symbols[i].price);
        printf("History:\n");
        int j;
        for (j = 0; j < MAX_HISTORY; j++) {
            if (symbols[i].history[j][0]!= '\0') {
                printf("%s\n", symbols[i].history[j]);
            } else {
                break;
            }
        }
        printf("\n");
    }
}

int main() {
    struct symbol symbols[MAX_SYMBOLS];
    int count = 0;

    add_symbol(symbols, count, "AAPL", 150.00);
    add_symbol(symbols, count, "MSFT", 200.00);
    add_symbol(symbols, count, "GOOG", 1000.00);

    update_price(symbols, count, "AAPL", 160.00);
    update_price(symbols, count, "MSFT", 210.00);

    print_symbols(symbols, count);

    return 0;
}