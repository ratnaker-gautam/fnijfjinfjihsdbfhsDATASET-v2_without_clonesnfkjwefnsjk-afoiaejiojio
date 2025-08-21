//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Stock {
    char name[20];
    double price;
    double change;
    int volume;
} Stock;

void updateStock(Stock *stock) {
    printf("Enter the name of the stock: ");
    scanf("%s", stock->name);

    printf("Enter the current price of the stock: ");
    scanf("%lf", &stock->price);

    printf("Enter the change in the price of the stock: ");
    scanf("%lf", &stock->change);

    printf("Enter the volume of the stock: ");
    scanf("%d", &stock->volume);
}

void displayStock(Stock *stock) {
    printf("Name: %s\n", stock->name);
    printf("Price: %.2lf\n", stock->price);
    printf("Change: %.2lf%\n", stock->change);
    printf("Volume: %d\n", stock->volume);
}

int main() {
    Stock stocks[MAX];

    for (int i = 0; i < MAX; i++) {
        stocks[i].name[0] = '\0';
        stocks[i].price = 0.0;
        stocks[i].change = 0.0;
        stocks[i].volume = 0;
    }

    int numStocks = 0;

    while (1) {
        printf("Enter 'add' to add a new stock, 'display' to display all stocks, or 'exit' to exit: ");
        char command[20];
        scanf("%s", command);

        if (strcmp(command, "add") == 0) {
            updateStock(&stocks[numStocks]);
            numStocks++;
        } else if (strcmp(command, "display") == 0) {
            for (int i = 0; i < numStocks; i++) {
                displayStock(&stocks[i]);
            }
        } else if (strcmp(command, "exit") == 0) {
            exit(0);
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}