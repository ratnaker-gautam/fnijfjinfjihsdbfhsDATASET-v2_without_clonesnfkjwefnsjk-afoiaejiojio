//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: expert-level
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

void calculate_stock_changes(void) {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].change_percentage = (stocks[i].current_price - stocks[i].previous_price) / stocks[i].previous_price * 100;
    }
}

void display_stock_changes(void) {
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        printf("%s: %.2f%% change\n", stocks[i].name, stocks[i].change_percentage);
    }
}

int main(void) {
    // Initialize the stocks array
    for (int i = 0; i < MAX_STOCK_NUM; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].current_price = 0.0;
        stocks[i].previous_price = 0.0;
        stocks[i].change_percentage = 0.0;
    }

    // Add some sample stocks
    strcpy(stocks[0].name, "Apple");
    stocks[0].current_price = 150.0;
    stocks[0].previous_price = 140.0;

    strcpy(stocks[1].name, "Microsoft");
    stocks[1].current_price = 200.0;
    stocks[1].previous_price = 190.0;

    // Calculate the stock changes
    calculate_stock_changes();

    // Display the stock changes
    display_stock_changes();

    return 0;
}