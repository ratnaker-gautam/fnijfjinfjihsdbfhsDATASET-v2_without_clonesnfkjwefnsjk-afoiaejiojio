//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STOCKS 10
#define MAX_NAME_LENGTH 20
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
} Stock;

void get_current_time(char* time_string) {
    time_t now = time(NULL);
    struct tm* current_time = localtime(&now);

    strftime(time_string, MAX_PRICE_LENGTH, "%Y-%m-%d %H:%M:%S", current_time);
}

int main() {
    char input_buffer[MAX_PRICE_LENGTH];
    Stock stocks[MAX_STOCKS];
    int num_stocks = 0;

    printf("Welcome to the Stock Market Tracker!\n");
    while (num_stocks < MAX_STOCKS) {
        printf("Enter the name of a stock (or type 'quit' to exit): ");
        fgets(input_buffer, MAX_PRICE_LENGTH, stdin);

        if (strcmp(input_buffer, "quit") == 0) {
            break;
        }

        Stock* new_stock = &stocks[num_stocks];
        strcpy(new_stock->name, input_buffer);
        new_stock->price = 0.0;
        num_stocks++;

        printf("Enter the current price of %s (or type'skip' to leave blank): ", new_stock->name);
        fgets(input_buffer, MAX_PRICE_LENGTH, stdin);

        if (strcmp(input_buffer, "skip")!= 0) {
            new_stock->price = atof(input_buffer);
        }

        get_current_time(input_buffer);
        printf("Stock %s added at %s with a price of $%.2f.\n", new_stock->name, input_buffer, new_stock->price);
    }

    while (1) {
        printf("\n");
        for (int i = 0; i < num_stocks; i++) {
            Stock* stock = &stocks[i];
            get_current_time(input_buffer);
            printf("%-20s $%.2f %s\n", stock->name, stock->price, input_buffer);
        }

        printf("\nPress any key to update prices...\n");
        fgetc(stdin);

        for (int i = 0; i < num_stocks; i++) {
            Stock* stock = &stocks[i];
            printf("Enter the new price for %s (or type'skip' to leave unchanged): ", stock->name);
            fgets(input_buffer, MAX_PRICE_LENGTH, stdin);

            if (strcmp(input_buffer, "skip")!= 0) {
                stock->price = atof(input_buffer);
            }
        }
    }

    return 0;
}