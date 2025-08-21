//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    char *name;
    double price;
    double change;
} Stock;

int main() {
    // Create an array of stocks
    Stock stocks[] = {
        {"Apple", 123.45, 1.23},
        {"Google", 789.12, 3.45},
        {"Microsoft", 567.89, 2.34},
        {"Amazon", 345.67, 1.56},
        {"Tesla", 234.56, 0.98}
    };

    // Get the number of stocks
    int num_stocks = sizeof(stocks) / sizeof(Stock);

    // Calculate the total value of the stocks
    double total_value = 0;
    for (int i = 0; i < num_stocks; i++) {
        total_value += stocks[i].price;
    }

    // Calculate the average price of the stocks
    double average_price = total_value / num_stocks;

    // Calculate the standard deviation of the stocks
    double standard_deviation = 0;
    for (int i = 0; i < num_stocks; i++) {
        standard_deviation += pow(stocks[i].price - average_price, 2);
    }
    standard_deviation /= num_stocks;
    standard_deviation = sqrt(standard_deviation);

    // Print the stock data
    printf("Stock Market Tracker\n");
    printf("--------------------\n");
    printf("Total Value: $%.2f\n", total_value);
    printf("Average Price: $%.2f\n", average_price);
    printf("Standard Deviation: $%.2f\n", standard_deviation);
    printf("\n");
    printf("Stock Data\n");
    printf("---------\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s: $%.2f (%.2f%%)\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }

    return 0;
}