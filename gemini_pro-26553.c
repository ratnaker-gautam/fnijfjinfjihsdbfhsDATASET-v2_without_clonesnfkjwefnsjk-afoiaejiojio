//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Structure to store stock data
typedef struct stock {
    char *name;
    double open;
    double high;
    double low;
    double close;
    double volume;
} stock;

// Function to compare two stocks by name
int compare_stocks(const void *a, const void *b) {
    const stock *stock1 = (const stock *)a;
    const stock *stock2 = (const stock *)b;
    return strcmp(stock1->name, stock2->name);
}

// Function to print stock data
void print_stock(stock *stock) {
    printf("%-20s %.2f %.2f %.2f %.2f %d\n", stock->name, stock->open, stock->high, stock->low, stock->close, (int)stock->volume);
}

// Function to calculate the mean of an array of doubles
double mean(double *data, int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += data[i];
    }
    return sum / size;
}

// Function to calculate the standard deviation of an array of doubles
double standard_deviation(double *data, int size) {
    double mean_value = mean(data, size);
    double sum_of_squared_differences = 0;
    for (int i = 0; i < size; i++) {
        sum_of_squared_differences += pow(data[i] - mean_value, 2);
    }
    return sqrt(sum_of_squared_differences / (size - 1));
}

// Function to calculate the correlation coefficient between two arrays of doubles
double correlation_coefficient(double *data1, double *data2, int size) {
    double mean1 = mean(data1, size);
    double mean2 = mean(data2, size);
    double sum_of_products = 0;
    for (int i = 0; i < size; i++) {
        sum_of_products += (data1[i] - mean1) * (data2[i] - mean2);
    }
    return sum_of_products / (size * standard_deviation(data1, size) * standard_deviation(data2, size));
}

// Main function
int main() {
    // Load stock data from a file
    FILE *fp = fopen("stocks.csv", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the number of stocks
    int num_stocks;
    fscanf(fp, "%d\n", &num_stocks);

    // Allocate memory for the stocks
    stock *stocks = malloc(num_stocks * sizeof(stock));

    // Read the stock data
    for (int i = 0; i < num_stocks; i++) {
        stocks[i].name = malloc(20 * sizeof(char));
        fscanf(fp, "%s %lf %lf %lf %lf %lf\n", stocks[i].name, &stocks[i].open, &stocks[i].high, &stocks[i].low, &stocks[i].close, &stocks[i].volume);
    }

    // Close the file
    fclose(fp);

    // Sort the stocks by name
    qsort(stocks, num_stocks, sizeof(stock), compare_stocks);

    // Print the stock data
    printf("%-20s %-10s %-10s %-10s %-10s %-10s\n", "Name", "Open", "High", "Low", "Close", "Volume");
    for (int i = 0; i < num_stocks; i++) {
        print_stock(&stocks[i]);
    }

    // Calculate the mean and standard deviation of the closing prices
    double *closing_prices = malloc(num_stocks * sizeof(double));
    for (int i = 0; i < num_stocks; i++) {
        closing_prices[i] = stocks[i].close;
    }
    double mean_closing_price = mean(closing_prices, num_stocks);
    double standard_deviation_closing_price = standard_deviation(closing_prices, num_stocks);

    // Calculate the correlation coefficient between the closing prices and the volumes
    double *volumes = malloc(num_stocks * sizeof(double));
    for (int i = 0; i < num_stocks; i++) {
        volumes[i] = stocks[i].volume;
    }
    double correlation_coefficient_closing_price_volume = correlation_coefficient(closing_prices, volumes, num_stocks);

    // Print the mean, standard deviation, and correlation coefficient
    printf("\nMean closing price: %.2f\n", mean_closing_price);
    printf("Standard deviation of closing price: %.2f\n", standard_deviation_closing_price);
    printf("Correlation coefficient between closing price and volume: %.2f\n", correlation_coefficient_closing_price_volume);

    // Free the memory
    for (int i = 0; i < num_stocks; i++) {
        free(stocks[i].name);
    }
    free(stocks);
    free(closing_prices);
    free(volumes);

    return EXIT_SUCCESS;
}