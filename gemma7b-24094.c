//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCK_NUM 10

typedef struct Stock {
    char name[20];
    double current_price;
    double previous_price;
    double change_percentage;
} Stock;

Stock stocks[MAX_STOCK_NUM];

void initialize_stocks() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].current_price = 0.0;
        stocks[i].previous_price = 0.0;
        stocks[i].change_percentage = 0.0;
    }
}

void update_stocks(char *name, double current_price) {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        if (strcmp(stocks[i].name, name) == 0) {
            stocks[i].current_price = current_price;
            stocks[i].previous_price = stocks[i].current_price;
            stocks[i].change_percentage = (stocks[i].current_price - stocks[i].previous_price) / stocks[i].previous_price * 100.0;
            return;
        }
    }

    // If the stock is not found, add it to the list
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        if (stocks[i].name[0] == '\0') {
            strcpy(stocks[i].name, name);
            stocks[i].current_price = current_price;
            stocks[i].previous_price = current_price;
            stocks[i].change_percentage = 0.0;
            return;
        }
    }

    // If the list is full, print an error message
    printf("Error: The list of stocks is full.\n");
}

void print_stocks() {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        if (stocks[i].name[0] != '\0') {
            printf("%s: $%.2lf, %%.2lf%% change\n", stocks[i].name, stocks[i].current_price, stocks[i].change_percentage);
        }
    }
}

int main() {
    initialize_stocks();

    // Update the stocks
    update_stocks("Apple", 100.0);
    update_stocks("Microsoft", 90.0);
    update_stocks("Amazon", 80.0);

    // Print the stocks
    print_stocks();

    return 0;
}