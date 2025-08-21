//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define STK_SIZE 100
#define MAX_STR_LEN 100

typedef struct {
    char name[MAX_STR_LEN];
    double price;
    double change;
} Stock;

void print_welcome_message() {
    printf("Welcome to the Stock Market Tracker!\n");
    printf("Today's stock market is full of surprises!\n");
    printf("Let's dive in and see how the market is doing today!\n\n");
}

void generate_random_stocks(Stock *stocks, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        strcpy(stocks[i].name, "Stock");
        char num_str[10];
        sprintf(num_str, "%d", i);
        strcat(stocks[i].name, num_str);
        stocks[i].price = (double)rand() / (double)RAND_MAX * 100.0;
        stocks[i].change = (double)rand() / (double)RAND_MAX * 10.0 - 5.0;
    }
}

void print_stocks(Stock *stocks, int size) {
    printf("Here are the stocks for today:\n");
    printf("%-20s%-15s%-15s\n", "Name", "Price", "Change");
    for (int i = 0; i < size; i++) {
        printf("%-20s$%-14.2f", stocks[i].name, stocks[i].price);
        if (stocks[i].change >= 0.0) {
            printf(" +%-.2f%%\n", stocks[i].change);
        } else {
            printf(" %-.2f%%\n", stocks[i].change);
        }
    }
}

void print_goodbye_message() {
    printf("\nThanks for using the Stock Market Tracker!\n");
    printf("Come back again soon to track the latest stock market trends!\n");
}

int main() {
    // Print welcome message
    print_welcome_message();

    // Generate random stocks
    Stock stocks[STK_SIZE];
    generate_random_stocks(stocks, STK_SIZE);

    // Print stocks
    print_stocks(stocks, STK_SIZE);

    // Print goodbye message
    print_goodbye_message();

    return 0;
}