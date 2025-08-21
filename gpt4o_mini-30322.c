//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPANIES 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float price;
    float change;
} Stock;

void displayStocks(Stock stocks[], int count);
void updateStocks(Stock stocks[], int count);
void generateRandomChange(Stock *stock);
void readStocksFromFile(const char *filename, Stock stocks[], int *count);
void writeStocksToFile(const char *filename, Stock stocks[], int count);

int main() {
    Stock stocks[MAX_COMPANIES];
    int count = 0;
    const char *filename = "stocks.txt";

    readStocksFromFile(filename, stocks, &count);
    
    int choice;
    do {
        printf("\nStock Market Tracker\n");
        printf("1. Display Stocks\n");
        printf("2. Update Stocks\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayStocks(stocks, count);
                break;
            case 2:
                updateStocks(stocks, count);
                writeStocksToFile(filename, stocks, count);
                break;
            case 3:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 3);

    return 0;
}

void displayStocks(Stock stocks[], int count) {
    printf("\nCurrent Stocks:\n");
    printf("%-20s %-10s %-10s\n", "Company Name", "Price", "Change");
    for (int i = 0; i < count; i++) {
        printf("%-20s $%-9.2f %-.2f%%\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
}

void updateStocks(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        generateRandomChange(&stocks[i]);
        stocks[i].price += stocks[i].change / 100 * stocks[i].price;  // Update price based on the percentage change
    }
    printf("\nStocks updated successfully.\n");
}

void generateRandomChange(Stock *stock) {
    float change = ((rand() % 100) - 50) / 10.0;  // change can vary between -5.0 to 5.0
    stock->change = change;
}

void readStocksFromFile(const char *filename, Stock stocks[], int *count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open stocks file");
        exit(EXIT_FAILURE);
    }

    while (fscanf(file, "%49s %f", stocks[*count].name, &stocks[*count].price) == 2) {
        stocks[*count].change = 0.0; // Initialize change
        (*count)++;
    }

    fclose(file);
}

void writeStocksToFile(const char *filename, Stock stocks[], int count) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Could not open file to write stocks");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %.2f\n", stocks[i].name, stocks[i].price);
    }

    fclose(file);
}