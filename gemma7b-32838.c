//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: genius
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store warehouse item information
typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

// Define a function to add an item to the warehouse
void addItem(Item *item) {
    printf("Enter item name: ");
    scanf("%s", item->name);
    printf("Enter item quantity: ");
    scanf("%d", &item->quantity);
    printf("Enter item price: ");
    scanf("%f", &item->price);
}

// Define a function to remove an item from the warehouse
void removeItem(Item *item) {
    printf("Enter item name: ");
    scanf("%s", item->name);
    printf("Enter item quantity to remove: ");
    scanf("%d", &item->quantity);
}

// Define a function to list all items in the warehouse
void listItems(Item *item) {
    printf("List of items:\n");
    for (int i = 0; i < item->quantity; i++) {
        printf("%s - %d - %.2f\n", item->name, item->quantity, item->price);
    }
}

int main() {
    // Create an array of items
    Item items[100];

    // Initialize the number of items to 0
    int numItems = 0;

    // Main loop
    while (1) {
        // Display the menu options
        printf("Enter 1 to add an item, 2 to remove an item, 3 to list items, or 4 to exit: ");

        // Get the user's input
        int choice = scanf("%d");

        // Process the user's input
        switch (choice) {
            case 1:
                addItem(&items[numItems]);
                numItems++;
                break;
            case 2:
                removeItem(&items[numItems]);
                numItems--;
                break;
            case 3:
                listItems(&items[numItems]);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid input.\n");
        }
    }

    return 0;
}