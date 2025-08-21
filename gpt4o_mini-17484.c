//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SYMBOLS 100 // Maximum number of stock symbols
#define MAX_NAME_LENGTH 50 // Maximum name length
#define MAX_LOG_LENGTH 256 // Maximum log message length
#define MAX_HISTORY_LENGTH 100 // Maximum historical price records

typedef struct {
    char name[MAX_NAME_LENGTH]; // Stock name
    char symbol[MAX_NAME_LENGTH]; // Stock symbol
    float prices[MAX_HISTORY_LENGTH]; // Historical prices
    int price_count; // Number of price records
} Stock;

Stock stock_list[MAX_SYMBOLS]; // List of stocks
int stock_count = 0; // Total stocks added 

void add_stock(const char* name, const char* symbol) {
    if (stock_count >= MAX_SYMBOLS) {
        printf("Stock list is full!\n");
        return;
    }

    strcpy(stock_list[stock_count].name, name);
    strcpy(stock_list[stock_count].symbol, symbol);
    stock_list[stock_count].price_count = 0;
    stock_count++;
    printf("Added stock: %s (%s)\n", name, symbol);
}

void log_price(const char* symbol, float price) {
    for (int i = 0; i < stock_count; ++i) {
        if (strcmp(stock_list[i].symbol, symbol) == 0) {
            if (stock_list[i].price_count >= MAX_HISTORY_LENGTH) {
                printf("Price log is full for %s!\n", symbol);
                return;
            }
            stock_list[i].prices[stock_list[i].price_count] = price;
            stock_list[i].price_count++;
            printf("Logged price %.2f for stock: %s\n", price, symbol);
            return;
        }
    }
    printf("Stock %s not found!\n", symbol);
}

void display_stock(const char* symbol) {
    for (int i = 0; i < stock_count; ++i) {
        if (strcmp(stock_list[i].symbol, symbol) == 0) {
            printf("Stock: %s (%s)\n", stock_list[i].name, stock_list[i].symbol);
            printf("Price history:\n");
            for (int j = 0; j < stock_list[i].price_count; ++j) {
                printf("%.2f ", stock_list[i].prices[j]);
            }
            printf("\n");
            return;
        }
    }
    printf("Stock %s not found!\n", symbol);
}

void display_all_stocks() {
    printf("All stocks in the tracker:\n");
    for (int i = 0; i < stock_count; ++i) {
        printf("%s (%s)\n", stock_list[i].name, stock_list[i].symbol);
    }
    printf("\n");
}

float average_price(const char* symbol) {
    for (int i = 0; i < stock_count; ++i) {
        if (strcmp(stock_list[i].symbol, symbol) == 0) {
            float sum = 0;
            for (int j = 0; j < stock_list[i].price_count; ++j) {
                sum += stock_list[i].prices[j];
            }
            return sum / stock_list[i].price_count; // Return average price
        }
    }
    printf("Stock %s not found for averaging!\n", symbol);
    return -1; // Error case
}

void simulate_market_changes() {
    srand(time(0));
    float percent_change;
    for (int i = 0; i < stock_count; ++i) {
        percent_change = ((rand() % 200) / 100.0) - 1.0; // Random change between -1 to +1
        float new_price = stock_list[i].prices[stock_list[i].price_count - 1] * (1 + percent_change);
        log_price(stock_list[i].symbol, new_price);
    }
}

void run_tracker() {
    add_stock("Apple Inc.", "AAPL");
    add_stock("Tesla Inc.", "TSLA");
    add_stock("Amazon.com Inc.", "AMZN");

    log_price("AAPL", 150.00);
    log_price("AAPL", 155.50);
    log_price("TSLA", 720.00);
    log_price("AMZN", 3400.00);
    
    printf("\nInitial Stock Listings:\n");
    display_all_stocks();

    printf("\nDisplay AAPL:\n");
    display_stock("AAPL");

    printf("\nSimulating market changes...\n");
    simulate_market_changes();

    printf("\nAfter market simulation:\n");
    display_stock("AAPL");
    display_stock("TSLA");
    display_stock("AMZN");

    float aapl_avg = average_price("AAPL");
    if (aapl_avg != -1) {
        printf("Average price of AAPL: %.2f\n", aapl_avg);
    }
}

int main() {
    run_tracker();
    return 0;
}