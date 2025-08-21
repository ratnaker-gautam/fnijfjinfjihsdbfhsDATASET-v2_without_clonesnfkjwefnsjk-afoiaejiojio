//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOCKS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    float change;
} Stock;

void addStock(Stock stocks[], int *count) {
    if (*count >= MAX_STOCKS) {
        printf("Stock limit reached!\n");
        return;
    }
    
    Stock newStock;
    printf("Enter stock name: ");
    scanf(" %[^\n]", newStock.name);
    printf("Enter stock price: ");
    scanf("%f", &(newStock.price));
    printf("Enter stock price change: ");
    scanf("%f", &(newStock.change));
    
    stocks[*count] = newStock;
    (*count)++;
    printf("Stock added successfully!\n");
}

void displayStocks(Stock stocks[], int count) {
    if (count == 0) {
        printf("No stocks available.\n");
        return;
    }
    
    printf("\nStock List:\n");
    printf("---------------------------------------------------------\n");
    printf("%-20s %-10s %-10s\n", "Stock Name", "Price", "Change");
    printf("---------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-20s $%-9.2f %+-.2f%%\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    
    printf("---------------------------------------------------------\n");
}

void updateStock(Stock stocks[], int count) {
    char stockName[MAX_NAME_LENGTH];
    printf("Enter the stock name to update: ");
    scanf(" %[^\n]", stockName);
    
    for (int i = 0; i < count; i++) {
        if (strcmp(stocks[i].name, stockName) == 0) {
            printf("Enter new price: ");
            scanf("%f", &(stocks[i].price));
            printf("Enter new change: ");
            scanf("%f", &(stocks[i].change));
            printf("Stock updated successfully!\n");
            return;
        }
    }
    
    printf("Stock not found!\n");
}

void deleteStock(Stock stocks[], int *count) {
    char stockName[MAX_NAME_LENGTH];
    printf("Enter the stock name to delete: ");
    scanf(" %[^\n]", stockName);
    
    for (int i = 0; i < *count; i++) {
        if (strcmp(stocks[i].name, stockName) == 0) {
            for (int j = i; j < *count - 1; j++) {
                stocks[j] = stocks[j + 1];
            }
            (*count)--;
            printf("Stock deleted successfully!\n");
            return;
        }
    }
    
    printf("Stock not found!\n");
}

void saveStocks(Stock stocks[], int count) {
    FILE *file = fopen("stocks.txt", "w");
    if (!file) {
        perror("Failed to open file");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %.2f %.2f\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }
    
    fclose(file);
    printf("Stocks saved to file successfully!\n");
}

void loadStocks(Stock stocks[], int *count) {
    FILE *file = fopen("stocks.txt", "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }
    
    while (fscanf(file, " %49[^\n] %f %f", stocks[*count].name, &(stocks[*count].price), &(stocks[*count].change)) == 3) {
        (*count)++;
    }
    
    fclose(file);
    printf("Stocks loaded from file successfully!\n");
}

int main() {
    Stock stocks[MAX_STOCKS];
    int count = 0;
    int choice;

    loadStocks(stocks, &count);

    while(1) {
        printf("\nStock Market Tracker\n");
        printf("1. Add Stock\n");
        printf("2. Display Stocks\n");
        printf("3. Update Stock\n");
        printf("4. Delete Stock\n");
        printf("5. Save Stocks\n");
        printf("6. Load Stocks\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: 
                addStock(stocks, &count);
                break;
            case 2: 
                displayStocks(stocks, count);
                break;
            case 3: 
                updateStock(stocks, count);
                break;
            case 4: 
                deleteStock(stocks, &count);
                break;
            case 5: 
                saveStocks(stocks, count);
                break;
            case 6: 
                loadStocks(stocks, &count);
                break;
            case 7:
                saveStocks(stocks, count);
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}