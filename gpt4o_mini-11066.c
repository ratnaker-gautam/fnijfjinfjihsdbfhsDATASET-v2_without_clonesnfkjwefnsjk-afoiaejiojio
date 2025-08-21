//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STOCKS 10
#define STOCK_NAME_LENGTH 10

typedef struct {
    char name[STOCK_NAME_LENGTH];
    float price;
} Stock;

void initialize_stocks(Stock stocks[], int size) {
    // Simulate the initialization of stock prices
    const char *stock_names[MAX_STOCKS] = {
        "AAPL", "GOOGL", "MSFT", "AMZN", "FB", "TSLA", "NFLX", "INTC", "NVDA", "CSCO"
    };
    
    for (int i = 0; i < size; i++) {
        strncpy(stocks[i].name, stock_names[i], STOCK_NAME_LENGTH);
        stocks[i].price = (float)(rand() % 1000) + ((float)(rand() % 100) / 100); // Price between 0.00 and 999.99
    }
}

void display_stocks(Stock stocks[], int size) {
    // Shannon believed in efficient communication. Here, we present our data clearly.
    printf("\n=== Stock Market Tracker ===\n");
    printf("%-10s %s\n", "Stock", "Price ($)");
    printf("--------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%-10s %.2f\n", stocks[i].name, stocks[i].price);
    }
}

void update_stock_prices(Stock stocks[], int size) {
    // Simulating price change as a form of information fluctuation
    for (int i = 0; i < size; i++) {
        float change_percentage = ((float)(rand() % 21) - 10.0) / 100.0; // Change between -10% and +10%
        stocks[i].price += stocks[i].price * change_percentage;
        if (stocks[i].price < 0) stocks[i].price = 0; // Prevent negative prices
    }
}

void log_stock_prices(Stock stocks[], int size) {
    // Logging for information retrieval and future analysis
    FILE *file = fopen("stock_log.txt", "a");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    
    for (int i = 0; i < size; i++) {
        fprintf(file, "%s: %.2f\n", stocks[i].name, stocks[i].price);
    }
    fprintf(file, "\n"); // New separator for logs
    fclose(file);
}

void display_logged_prices() {
    // Displaying historical price log
    printf("\n=== Historical Stock Prices ===\n");
    FILE *file = fopen("stock_log.txt", "r");
    if (file == NULL) {
        printf("Error opening log file!\n");
        return;
    }
    
    char line[50];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Stock stocks[MAX_STOCKS];
    initialize_stocks(stocks, MAX_STOCKS);
    
    char command[10];
    
    do {
        printf("\nEnter command (view/update/log/historical/exit): ");
        scanf("%s", command);
        
        if (strcmp(command, "view") == 0) {
            display_stocks(stocks, MAX_STOCKS);
        }
        else if (strcmp(command, "update") == 0) {
            update_stock_prices(stocks, MAX_STOCKS);
            printf("Stock prices updated.\n");
        }
        else if (strcmp(command, "log") == 0) {
            log_stock_prices(stocks, MAX_STOCKS);
            printf("Current stock prices logged.\n");
        }
        else if (strcmp(command, "historical") == 0) {
            display_logged_prices();
        }
    } while (strcmp(command, "exit") != 0);
    
    printf("Exiting Stock Market Tracker. Stay informed!\n");
    return 0;
}