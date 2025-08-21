//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to represent a stock
typedef struct Stock {
    char symbol[10];
    float price;
    float change;
} Stock;

// Function to compare two stocks by their price
int compare_stocks(const void *a, const void *b) {
    const Stock *stock1 = (const Stock *)a;
    const Stock *stock2 = (const Stock *)b;
    return stock1->price - stock2->price;
}

// Function to get the current time
time_t get_current_time() {
    time_t t;
    time(&t);
    return t;
}

// Function to generate a random stock price
float generate_random_price() {
    return (float)(rand() % 1000) / 100;
}

// Function to generate a random stock change
float generate_random_change() {
    return (float)(rand() % 200) / 100 - 0.1;
}

// Function to generate a random stock symbol
void generate_random_symbol(char *symbol) {
    const char *alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    for (int i = 0; i < 3; i++) {
        symbol[i] = alphabet[rand() % 26];
    }
    symbol[3] = '\0';
}

// Function to print a stock
void print_stock(const Stock *stock) {
    printf("%s: $%.2f (%.2f%%)\n", stock->symbol, stock->price, stock->change);
}

// Function to print a list of stocks
void print_stocks(const Stock *stocks, int num_stocks) {
    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }
}

// Function to main
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of stocks
    const int num_stocks = 10;
    Stock stocks[num_stocks];

    // Generate random stocks
    for (int i = 0; i < num_stocks; i++) {
        generate_random_symbol(stocks[i].symbol);
        stocks[i].price = generate_random_price();
        stocks[i].change = generate_random_change();
    }

    // Print the current time
    time_t current_time = get_current_time();
    printf("Current time: %s\n", ctime(&current_time));

    // Sort the stocks by their price
    qsort(stocks, num_stocks, sizeof(Stock), compare_stocks);

    // Print the sorted stocks
    printf("Sorted stocks by price:\n");
    print_stocks(stocks, num_stocks);

    return 0;
}