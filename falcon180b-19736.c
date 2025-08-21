//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
} Item;

void addItem(Item items[], int *itemCount) {
    printf("Enter item name: ");
    scanf("%s", (*itemCount)? items[*itemCount - 1].name : "");
    printf("Enter item price: $");
    scanf("%lf", &items[*itemCount].price);
    (*itemCount)++;
}

void printItems(Item items[], int itemCount) {
    printf("Items:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%s - $%.2lf\n", items[i].name, items[i].price);
    }
}

void calculateTotal(Item items[], int itemCount, double *total) {
    *total = 0.0;
    for (int i = 0; i < itemCount; i++) {
        *total += items[i].price;
    }
}

int main() {
    Item items[MAX_ITEMS];
    int itemCount = 0;

    printf("Welcome to the Expense Tracker!\n\n");

    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Add item\n");
        printf("2. Print items\n");
        printf("3. Calculate total\n");
        printf("4. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addItem(items, &itemCount);
                break;
            case 2:
                printItems(items, itemCount);
                break;
            case 3:
                double total = 0.0;
                calculateTotal(items, itemCount, &total);
                printf("\nTotal: $%.2lf\n", total);
                break;
            case 4:
                printf("\nExiting program...\n");
                return 0;
            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    }

    return 0;
}