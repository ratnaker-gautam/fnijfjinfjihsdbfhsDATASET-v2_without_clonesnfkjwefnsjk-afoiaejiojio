//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Structure to store stock data
typedef struct {
    char *symbol;
    double open;
    double high;
    double low;
    double close;
    double volume;
} Stock;

// Function to compare two stocks by their closing price
int compare_stocks(const void *a, const void *b) {
    const Stock *stock1 = (const Stock *)a;
    const Stock *stock2 = (const Stock *)b;

    return stock1->close - stock2->close;
}

// Function to calculate the mean of a list of stocks
double mean(Stock *stocks, int n) {
    double sum = 0;

    for (int i = 0; i < n; i++) {
        sum += stocks[i].close;
    }

    return sum / n;
}

// Function to calculate the standard deviation of a list of stocks
double standard_deviation(Stock *stocks, int n) {
    double mean_value = mean(stocks, n);

    double sum_of_squared_differences = 0;

    for (int i = 0; i < n; i++) {
        sum_of_squared_differences += pow((stocks[i].close - mean_value), 2);
    }

    return sqrt(sum_of_squared_differences / (n - 1));
}

// Function to print a list of stocks
void print_stocks(Stock *stocks, int n) {
    for (int i = 0; i < n; i++) {
        printf("%s %.2f %.2f %.2f %.2f %.2f\n", stocks[i].symbol, stocks[i].open, stocks[i].high,
               stocks[i].low, stocks[i].close, stocks[i].volume);
    }
}

int main() {
    // Read in the stock data
    FILE *fp = fopen("stocks.csv", "r");

    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[1024];

    int n = 0;

    while (fgets(line, sizeof(line), fp)) {
        n++;
    }

    rewind(fp);

    Stock *stocks = malloc(n * sizeof(Stock));

    int i = 0;

    while (fgets(line, sizeof(line), fp)) {
        char *token = strtok(line, ",");

        stocks[i].symbol = strdup(token);

        token = strtok(NULL, ",");

        stocks[i].open = atof(token);

        token = strtok(NULL, ",");

        stocks[i].high = atof(token);

        token = strtok(NULL, ",");

        stocks[i].low = atof(token);

        token = strtok(NULL, ",");

        stocks[i].close = atof(token);

        token = strtok(NULL, ",");

        stocks[i].volume = atof(token);

        i++;
    }

    fclose(fp);

    // Sort the stocks by their closing price
    qsort(stocks, n, sizeof(Stock), compare_stocks);

    // Calculate the mean and standard deviation of the stocks
    double mean_value = mean(stocks, n);
    double standard_deviation_value = standard_deviation(stocks, n);

    // Print the sorted stocks
    printf("Sorted stocks by closing price:\n");
    print_stocks(stocks, n);

    // Print the mean and standard deviation of the stocks
    printf("\nMean: %.2f\n", mean_value);
    printf("Standard deviation: %.2f\n", standard_deviation_value);

    // Free the memory allocated for the stocks
    for (int i = 0; i < n; i++) {
        free(stocks[i].symbol);
    }

    free(stocks);

    return EXIT_SUCCESS;
}