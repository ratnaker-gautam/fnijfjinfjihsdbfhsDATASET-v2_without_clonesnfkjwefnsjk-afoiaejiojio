//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/sysinfo.h>

#define MAX_STOCKS 100
#define LINE_LENGTH 256
#define FILE_NAME "/tmp/stock_tickers.txt"

// Stock struct with fields for symbol, name, and current price
typedef struct {
    char symbol[5];
    char name[20];
    float price;
} Stock;

// Function to fetch stock prices from yahoo finance using wget
void getStockPrices(Stock stocks[]) {
    int i;
    char command[LINE_LENGTH];

    for (i = 0; i < MAX_STOCKS; i++) {
        // Format command for wget to fetch stock prices from yahoo finance
        sprintf(command, "wget -qO stock_%s.tmp 'https://query1.finance.yahoo.com/v7/finance/download/%s%3AUSD?period1=%ld&period2=%ld&interval=1min&events=history&includeAdjustedClose=true'", stocks[i].symbol, stocks[i].symbol, time(NULL) - 86400, time(NULL));

        // Execute command and read output into a temp file
        system(command);
        FILE *fp = fopen(strcat(stocks[i].symbol, ".tmp"), "r");

        // Parse the output file and extract the current price
        char line[LINE_LENGTH];
        char *token;
        while (fgets(line, LINE_LENGTH, fp) != NULL) {
            token = strtok(line, ",");
            if (strcmp(token, "Close") == 0) {
                token = strtok(NULL, ",");
                stocks[i].price = atof(token);
                break;
            }
        }

        fclose(fp);
        unlink(strcat(stocks[i].symbol, ".tmp"));
    }
}

// Function to display the current stock prices
void displayStockPrices(Stock stocks[]) {
    int i;

    printf("\nCURRENT STOCK PRICES\n-----------------------\n");

    for (i = 0; i < MAX_STOCKS; i++) {
        printf("%-5s %-20s: $%.2f\n", stocks[i].symbol, stocks[i].name, stocks[i].price);
    }
}

// Function to initialize the stock structs with symbols and names
void initStocks(Stock stocks[]) {
    int i;

    for (i = 0; i < MAX_STOCKS; i++) {
        strcpy(stocks[i].symbol, "AAPL");
        strcpy(stocks[i].name, "Apple Inc.");
    }

    for (i = 1; i < MAX_STOCKS; i++) {
        stocks[i].symbol[0] += i;
        stocks[i].name[0] = (stocks[i-1].name[0] + 1) % 26;
    }
}

int main() {
    Stock stocks[MAX_STOCKS];

    // Initialize stock structs with symbols and names
    initStocks(stocks);

    // Fetch the current stock prices
    getStockPrices(stocks);

    // Display the current stock prices
    displayStockPrices(stocks);

    return 0;
}