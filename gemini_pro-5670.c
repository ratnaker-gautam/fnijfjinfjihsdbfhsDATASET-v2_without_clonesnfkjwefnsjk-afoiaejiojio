//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store stock information
typedef struct Stock {
    char symbol[10];      // Stock symbol (e.g., AAPL)
    double price;         // Current stock price
    double change;        // Change in stock price since previous day
    double percentChange; // Percentage change in stock price since previous day
} Stock;

// Function to print stock information
void printStock(Stock stock) {
    printf("%s: $%.2f (", stock.symbol, stock.price);
    if (stock.change > 0) {
        printf("+");
    }
    printf("%.2f%%)\n", stock.percentChange);
}

// Function to get stock information from a CSV file
Stock* getStocksFromFile(char* filename, int* numStocks) {
    *numStocks = 0;

    // Open the file
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return NULL;
    }

    // Count the number of stocks in the file
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        (*numStocks)++;
    }

    // Allocate memory for the stocks
    Stock* stocks = malloc(*numStocks * sizeof(Stock));

    // Reset the file pointer to the beginning of the file
    fseek(file, 0, SEEK_SET);

    // Parse the file and store the stock information in the array
    int i = 0;
    while (fgets(line, sizeof(line), file)) {
        char* symbol = strtok(line, ",");
        stocks[i].price = atof(strtok(NULL, ","));
        stocks[i++].change = atof(strtok(NULL, ","));
    }

    // Close the file
    fclose(file);

    return stocks;
}

// Function to track the stock market in real time
void trackStockMarket(Stock* stocks, int numStocks) {
    // Get the current time
    time_t now = time(NULL);

    // Print the current time
    printf("Current time: %s\n", ctime(&now));

    // Print the stock information
    for (int i = 0; i < numStocks; i++) {
        printStock(stocks[i]);
    }
}

int main() {
    // Get the stock information from a file
    int numStocks;
    Stock* stocks = getStocksFromFile("stocks.csv", &numStocks);

    // Track the stock market in real time
    while (1) {
        trackStockMarket(stocks, numStocks);

        // Sleep for 5 seconds
        sleep(5);
    }

    // Free the memory allocated for the stocks
    free(stocks);

    return 0;
}