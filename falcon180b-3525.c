//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    float cost;
} Item;

int main() {
    int numItems;
    int currentItem = 0;
    Item items[MAX_ITEMS];

    // Initialize items array
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(items[i].name, "");
        strcpy(items[i].description, "");
        items[i].cost = 0.0;
    }

    // Prompt user for number of items
    printf("Enter the number of items: ");
    if (scanf("%d", &numItems)!= 1) {
        printf("Invalid input.\n");
        return 1;
    }

    // Loop through each item
    for (int i = 0; i < numItems; i++) {
        // Get item name
        printf("Enter the name of the %dth item: ", i+1);
        scanf("%s", items[currentItem].name);

        // Get item description
        printf("Enter the description of the %dth item: ", i+1);
        scanf("%s", items[currentItem].description);

        // Get item cost
        printf("Enter the cost of the %dth item: $", i+1);
        if (scanf("%f", &items[currentItem].cost)!= 1) {
            printf("Invalid input.\n");
            return 1;
        }

        // Increment current item
        currentItem++;
    }

    // Print total cost
    float totalCost = 0.0;
    for (int i = 0; i < currentItem; i++) {
        totalCost += items[i].cost;
    }
    printf("Total cost: $%.2f\n", totalCost);

    // Print items
    printf("Items:\n");
    for (int i = 0; i < currentItem; i++) {
        printf("%s: $%.2f\n", items[i].name, items[i].cost);
    }

    return 0;
}