//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPANIES 50
#define MAX_SYMBOL_LENGTH 10
#define BUFFER_SIZE 100

typedef struct {
    char symbol[MAX_SYMBOL_LENGTH + 1];
    float price;
    float change;
    float change_percent;
} Stock;

void get_latest_price(char symbol[], float *price, float *change, float *change_percent);

int main() {
    Stock companies[MAX_COMPANIES];
    int num_companies = 0;
    char input[BUFFER_SIZE];

    while (1) {
        printf("Enter a stock symbol (or type 'quit' to exit): ");
        fgets(input, BUFFER_SIZE, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "quit") == 0) {
            break;
        }

        if (num_companies >= MAX_COMPANIES) {
            printf("Max number of companies reached.\n");
            continue;
        }

        strncpy(companies[num_companies].symbol, input, MAX_SYMBOL_LENGTH);
        get_latest_price(input, &companies[num_companies].price, &companies[num_companies].change, &companies[num_companies].change_percent);
        num_companies++;
    }

    printf("\nCurrent Portfolio:\n");
    for (int i = 0; i < num_companies; i++) {
        printf("%s: $%.2f (%.2f%%)\n", companies[i].symbol, companies[i].price, companies[i].change_percent);
    }

    return 0;
}

void get_latest_price(char symbol[], float *price, float *change, float *change_percent) {
    FILE *file;
    char line[BUFFER_SIZE];
    int index = -1;

    file = fopen("stock_prices.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    while (fgets(line, BUFFER_SIZE, file)) {
        char symbol_check[MAX_SYMBOL_LENGTH + 1];
        sscanf(line, "%s%f%f%f", symbol_check, price, change, change_percent);

        if (strcmp(symbol_check, symbol) == 0) {
            index = ftell(file) / sizeof(Stock);
            fclose(file);
            return;
        }
    }

    fclose(file);
    *price = 0.0;
    *change = 0.0;
    *change_percent = 0.0;
}