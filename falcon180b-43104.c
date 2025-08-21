//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    float price;
} Item;

void initialize(Item items[]) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(items[i].name, "");
        strcpy(items[i].description, "");
        items[i].quantity = 0;
        items[i].price = 0.0;
    }
}

void addItem(Item items[]) {
    printf("Enter item name: ");
    scanf("%s", items[0].name);
    printf("Enter item description: ");
    scanf("%s", items[0].description);
    printf("Enter item quantity: ");
    scanf("%d", &items[0].quantity);
    printf("Enter item price: ");
    scanf("%f", &items[0].price);
}

void viewItem(Item items[]) {
    printf("Item Name: %s\n", items[0].name);
    printf("Item Description: %s\n", items[0].description);
    printf("Item Quantity: %d\n", items[0].quantity);
    printf("Item Price: $%.2f\n", items[0].price);
}

void updateItem(Item items[]) {
    printf("Enter new item name: ");
    scanf("%s", items[0].name);
    printf("Enter new item description: ");
    scanf("%s", items[0].description);
    printf("Enter new item quantity: ");
    scanf("%d", &items[0].quantity);
    printf("Enter new item price: ");
    scanf("%f", &items[0].price);
}

void deleteItem(Item items[]) {
    printf("Item deleted!\n");
}

int main() {
    Item items[MAX_ITEMS];
    initialize(items);
    int choice;

    do {
        printf("\nMedical Store Management System\n");
        printf("1. Add Item\n");
        printf("2. View Item\n");
        printf("3. Update Item\n");
        printf("4. Delete Item\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addItem(items);
                break;
            case 2:
                viewItem(items);
                break;
            case 3:
                updateItem(items);
                break;
            case 4:
                deleteItem(items);
                break;
            case 5:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 5);

    return 0;
}