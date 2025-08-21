//Code Llama-13B DATASET v1.0 Category: Stock market tracker ; Style: dynamic
/*
 * Stock market tracker program
 *
 * Uses a dynamic array to store stock prices and calculates the average price.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100

struct stock {
    char name[30];
    float price;
};

void add_stock(struct stock *stocks, int *size, char *name, float price) {
    // Add a new stock to the array
    if (*size == MAX_STOCKS) {
        printf("Maximum number of stocks reached.\n");
        return;
    }
    strcpy(stocks[*size].name, name);
    stocks[*size].price = price;
    (*size)++;
}

float calculate_average(struct stock *stocks, int size) {
    // Calculate the average price of all stocks
    float total = 0;
    for (int i = 0; i < size; i++) {
        total += stocks[i].price;
    }
    return total / size;
}

int main() {
    // Initialize the array and size variable
    struct stock stocks[MAX_STOCKS];
    int size = 0;

    // Add some stocks to the array
    add_stock(stocks, &size, "Google", 100.50);
    add_stock(stocks, &size, "Apple", 120.25);
    add_stock(stocks, &size, "Microsoft", 80.10);
    add_stock(stocks, &size, "Amazon", 90.30);
    add_stock(stocks, &size, "Facebook", 110.40);

    // Calculate the average price of all stocks
    float average = calculate_average(stocks, size);
    printf("Average price: %.2f\n", average);

    return 0;
}