//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100
#define MAX_PRICE 10000

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    float price;
} MenuItem;

void addMenuItem(MenuItem menuItems[], int numItems, char* name, char* description, float price) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    int index = numItems;
    strcpy(menuItems[index].name, name);
    strcpy(menuItems[index].description, description);
    menuItems[index].price = price;

    numItems++;
}

void displayMenu(MenuItem menuItems[], int numItems) {
    if (numItems == 0) {
        printf("No items available.\n");
        return;
    }

    printf("Menu:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s - $%.2f\n", i+1, menuItems[i].name, menuItems[i].price);
    }
}

void processOrder(MenuItem menuItems[], int numItems, char* order) {
    int itemIndex = -1;
    char* token = strtok(order, " ");
    while (token!= NULL) {
        if (isdigit(token[0])) {
            int itemNum = atoi(token);
            if (itemNum > 0 && itemNum <= numItems) {
                itemIndex = itemNum - 1;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    if (itemIndex == -1) {
        printf("Invalid item number.\n");
        return;
    }

    MenuItem* item = &menuItems[itemIndex];
    printf("You ordered %s for $%.2f.\n", item->name, item->price);
}

int main() {
    MenuItem menuItems[MAX_ITEMS];
    int numItems = 0;

    addMenuItem(menuItems, numItems, "Coffee", "A hot cup of coffee", 3.50);
    addMenuItem(menuItems, numItems, "Tea", "A refreshing cup of tea", 2.50);
    addMenuItem(menuItems, numItems, "Pastry", "A delicious pastry", 2.00);

    int choice;
    do {
        displayMenu(menuItems, numItems);
        printf("Enter your choice (1-%d): ", numItems);
        scanf("%d", &choice);

        char order[MAX_DESCRIPTION_LEN];
        printf("Enter your order: ");
        scanf("%s", order);

        processOrder(menuItems, numItems, order);
        printf("\n");

    } while (choice!= 0);

    return 0;
}