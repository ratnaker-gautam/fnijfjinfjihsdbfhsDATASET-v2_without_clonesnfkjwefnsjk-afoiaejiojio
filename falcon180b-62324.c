//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 100
#define MAX_NAME_LEN 50
#define MAX_PRICE_HISTORY 100

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int price_history_index;
    double price_history[MAX_PRICE_HISTORY];
} Symbol;

int num_symbols = 0;
Symbol symbols[MAX_SYMBOLS];

void add_symbol(char* name, double price) {
    if (num_symbols >= MAX_SYMBOLS) {
        printf("Error: Too many symbols.\n");
        return;
    }

    strcpy(symbols[num_symbols].name, name);
    symbols[num_symbols].price = price;
    symbols[num_symbols].price_history_index = 0;
    symbols[num_symbols].price_history[0] = price;

    num_symbols++;
}

void update_symbol_price(char* name, double price) {
    int i;

    for (i = 0; i < num_symbols; i++) {
        if (strcmp(symbols[i].name, name) == 0) {
            symbols[i].price = price;
            symbols[i].price_history[symbols[i].price_history_index++ % MAX_PRICE_HISTORY] = price;
            break;
        }
    }
}

void print_symbols() {
    int i;

    for (i = 0; i < num_symbols; i++) {
        printf("%s: $%.2f\n", symbols[i].name, symbols[i].price);
    }
}

void print_price_history(char* name) {
    int i, j;

    for (i = 0; i < num_symbols; i++) {
        if (strcmp(symbols[i].name, name) == 0) {
            for (j = symbols[i].price_history_index - 1; j >= 0; j--) {
                printf("%s: $%.2f\n", symbols[i].name, symbols[i].price_history[j]);
            }
            break;
        }
    }
}

int main() {
    int choice;

    do {
        printf("1. Add symbol\n");
        printf("2. Update symbol price\n");
        printf("3. Print symbols\n");
        printf("4. Print price history\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[MAX_NAME_LEN];
            double price;

            printf("Enter symbol name: ");
            scanf("%s", name);

            printf("Enter symbol price: ");
            scanf("%lf", &price);

            add_symbol(name, price);
            break;

        case 2:
            char name2[MAX_NAME_LEN];
            double price2;

            printf("Enter symbol name: ");
            scanf("%s", name2);

            printf("Enter new symbol price: ");
            scanf("%lf", &price2);

            update_symbol_price(name2, price2);
            break;

        case 3:
            print_symbols();
            break;

        case 4:
            char name3[MAX_NAME_LEN];

            printf("Enter symbol name: ");
            scanf("%s", name3);

            print_price_history(name3);
            break;

        case 5:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}