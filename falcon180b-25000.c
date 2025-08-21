//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50
#define MAX_HISTORY_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int history_index;
    float history[MAX_HISTORY_LENGTH];
} Stock;

void init_stock(Stock* stock, char* name, float price) {
    strncpy(stock->name, name, MAX_NAME_LENGTH);
    stock->price = price;
    stock->history_index = 0;
    for (int i = 0; i < MAX_HISTORY_LENGTH; i++) {
        stock->history[i] = 0;
    }
}

void add_history(Stock* stock, float price) {
    if (stock->history_index >= MAX_HISTORY_LENGTH) {
        return;
    }
    stock->history[stock->history_index++] = price;
}

float get_average_price(Stock* stock) {
    float sum = 0;
    int count = 0;
    for (int i = 0; i < stock->history_index; i++) {
        sum += stock->history[i];
        count++;
    }
    return sum / count;
}

void print_stock(Stock* stock) {
    printf("Name: %s\n", stock->name);
    printf("Price: $%.2f\n", stock->price);
    printf("Average price: $%.2f\n", get_average_price(stock));
}

int main() {
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    char input[100];
    while (fgets(input, 100, stdin)!= NULL) {
        if (strncmp(input, "ADD", 3) == 0) {
            char* name = strtok(input, " ");
            float price = strtof(strtok(NULL, " "), NULL);

            for (int i = 0; i < num_stocks; i++) {
                if (strcmp(stocks[i].name, name) == 0) {
                    printf("Stock already exists.\n");
                    break;
                }
            }

            if (num_stocks >= MAX_STOCKS) {
                printf("Maximum number of stocks reached.\n");
            } else {
                init_stock(&stocks[num_stocks], name, price);
                num_stocks++;
            }
        } else if (strncmp(input, "PRINT", 5) == 0) {
            char* name = strtok(input, " ");

            for (int i = 0; i < num_stocks; i++) {
                if (strcmp(stocks[i].name, name) == 0) {
                    print_stock(&stocks[i]);
                    break;
                }
            }
        }
    }

    return 0;
}