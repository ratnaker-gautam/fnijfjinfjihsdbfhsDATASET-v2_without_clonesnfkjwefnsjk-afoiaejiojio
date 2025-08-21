//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int quantity;
} stock;

void init_stock(stock *s) {
    s->price = 0;
    s->quantity = 0;
    strcpy(s->name, "");
}

void print_stock(const stock *s) {
    printf("Name: %s\n", s->name);
    printf("Price: $%.2f\n", s->price);
    printf("Quantity: %d\n\n", s->quantity);
}

int main() {
    stock portfolio[MAX_STOCKS];
    int num_stocks = 0;
    char input[80];

    srand(time(NULL));

    while (num_stocks < MAX_STOCKS) {
        printf("Enter the name of a stock (or type 'done' when finished): ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "done") == 0) {
            break;
        }

        init_stock(&portfolio[num_stocks]);
        strncpy(portfolio[num_stocks].name, input, MAX_NAME_LEN - 1);
        portfolio[num_stocks].name[MAX_NAME_LEN - 1] = '\0';
        num_stocks++;
    }

    printf("Your portfolio:\n");

    for (int i = 0; i < num_stocks; i++) {
        print_stock(&portfolio[i]);
    }

    return 0;
}