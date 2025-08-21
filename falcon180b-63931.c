//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of stocks that can be tracked
#define MAX_STOCKS 10

// Define the structure for each stock
typedef struct {
    char name[20];
    double price;
} Stock;

// Declare the array of stocks
Stock stocks[MAX_STOCKS];

// Declare the function prototypes
void addStock(Stock* stock);
void updateStock(Stock* stock);
void deleteStock(int index);
void displayStocks();
void sortStocks();

int main() {
    int choice;
    char choiceStr[20];
    int index;

    // Initialize the stocks array
    for (int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].price = 0.0;
        strcpy(stocks[i].name, "");
    }

    // Welcome message
    printf("Welcome to the Stock Market Tracker!\n");

    do {
        printf("\nPlease enter your choice:\n");
        scanf("%s", choiceStr);

        if (isdigit(choiceStr[0])) {
            index = atoi(choiceStr);

            if (index >= 0 && index < MAX_STOCKS) {
                switch (choiceStr[0]) {
                    case '1':
                        addStock(&stocks[index]);
                        break;
                    case '2':
                        updateStock(&stocks[index]);
                        break;
                    case '3':
                        deleteStock(index);
                        break;
                }
            } else {
                printf("Invalid index.\n");
            }
        } else if (strcmp(choiceStr, "4") == 0) {
            displayStocks();
        } else if (strcmp(choiceStr, "5") == 0) {
            sortStocks();
        } else {
            printf("Invalid choice.\n");
        }

    } while (strcmp(choiceStr, "6")!= 0);

    return 0;
}

// Function to add a new stock
void addStock(Stock* stock) {
    printf("Enter the name of the stock: ");
    scanf("%s", stock->name);

    printf("Enter the current price of the stock: ");
    scanf("%lf", &stock->price);
}

// Function to update the price of a stock
void updateStock(Stock* stock) {
    printf("Enter the new price of the stock: ");
    scanf("%lf", &stock->price);
}

// Function to delete a stock
void deleteStock(int index) {
    strcpy(stocks[index].name, "");
    stocks[index].price = 0.0;
}

// Function to display all stocks
void displayStocks() {
    printf("\nCurrent Stock Prices:\n");

    for (int i = 0; i < MAX_STOCKS; i++) {
        if (stocks[i].price!= 0.0) {
            printf("%-20s $%.2f\n", stocks[i].name, stocks[i].price);
        }
    }
}

// Function to sort the stocks by price
void sortStocks() {
    for (int i = 0; i < MAX_STOCKS - 1; i++) {
        for (int j = i + 1; j < MAX_STOCKS; j++) {
            if (stocks[i].price > stocks[j].price) {
                Stock temp = stocks[i];
                stocks[i] = stocks[j];
                stocks[j] = temp;
            }
        }
    }
}