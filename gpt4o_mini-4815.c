//GPT-4o-mini DATASET v1.0 Category: Stock market tracker ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STOCKS 5

typedef struct {
    char name[50];
    float price;
    float change;
} Stock;

void createStocks(Stock stocks[]) {
    strcpy(stocks[0].name, "Cheerful Inc.");
    strcpy(stocks[1].name, "Bliss Co.");
    strcpy(stocks[2].name, "Happy Tech");
    strcpy(stocks[3].name, "Sunny Solutions");
    strcpy(stocks[4].name, "Joyful Ventures");

    srand(time(0)); // Seed the random number generator

    for(int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].price = (rand() % 10000) / 100.0; // random price between 0.00 and 100.00
        stocks[i].change = ((rand() % 200) - 100) / 100.0; // random change between -1.00 and 1.00
    }
}

void displayStocks(Stock stocks[]) {
    printf("\n---- Cheerful Stock Market Tracker ----\n");
    printf("Stock Name            Price     Change\n");
    printf("-----------------------------------------\n");

    for(int i = 0; i < MAX_STOCKS; i++) {
        printf("%-20s $%6.2f   %+5.2f%%\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }

    printf("-----------------------------------------\n");
}

void updateStockPrices(Stock stocks[]) {
    for(int i = 0; i < MAX_STOCKS; i++) {
        stocks[i].price += (rand() % 200 - 100) / 100.0; // Change price randomly by -1.00 to +1.00
        stocks[i].change = ((rand() % 200) - 100) / 100.0; // Update change randomly
    }
}

void searchStock(Stock stocks[]) {
    char searchName[50];
    printf("\nEnter the name of the stock to search for: ");
    scanf("%s", searchName);

    int found = 0;

    for(int i = 0; i < MAX_STOCKS; i++) {
        if(strcasecmp(stocks[i].name, searchName) == 0) {
            printf("Stock found: %s - Price: $%.2f - Change: %+5.2f%%\n", stocks[i].name, stocks[i].price, stocks[i].change);
            found = 1;
            break;
        }
    }

    if(!found) {
        printf("Oops! No stock found with the name '%s'.\n", searchName);
    }
}

void cheerfulMessage() {
    printf("Thank you for using the Cheerful Stock Market Tracker!\n");
    printf("Keep smiling and investing wisely!\n");
}

int main() {
    Stock stocks[MAX_STOCKS];
    int choice;

    createStocks(stocks);

    do {
        printf("\n1. Display Stocks\n");
        printf("2. Update Stock Prices\n");
        printf("3. Search for a Stock\n");
        printf("4. Exit\n");
        printf("Choose an option (1-4): ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                displayStocks(stocks);
                break;
            case 2:
                updateStockPrices(stocks);
                printf("Stock prices updated! Hooray!\n");
                break;
            case 3:
                searchStock(stocks);
                break;
            case 4:
                cheerfulMessage();
                break;
            default:
                printf("Invalid choice, please try again! 😄\n");
        }
    } while(choice != 4);

    return 0;
}