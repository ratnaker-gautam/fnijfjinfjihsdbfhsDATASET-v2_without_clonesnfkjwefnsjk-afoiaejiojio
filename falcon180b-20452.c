//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for medical store inventory
struct Inventory {
    char name[50];
    int quantity;
    float price;
};

// Function to initialize inventory with default values
void initInventory(struct Inventory* inv) {
    strcpy(inv->name, "");
    inv->quantity = 0;
    inv->price = 0.0;
}

// Function to add new item to inventory
void addItem(struct Inventory* inv, char* name, int quantity, float price) {
    strcpy(inv->name, name);
    inv->quantity = quantity;
    inv->price = price;
}

// Function to display inventory
void displayInventory(struct Inventory* inv) {
    printf("Name: %s\n", inv->name);
    printf("Quantity: %d\n", inv->quantity);
    printf("Price: $%.2f\n\n", inv->price);
}

// Function to update inventory quantity
void updateQuantity(struct Inventory* inv, int quantity) {
    inv->quantity += quantity;
}

// Function to calculate total cost of items in inventory
float calculateTotalCost(struct Inventory* inv, int quantity) {
    return inv->price * quantity;
}

// Main function to simulate medical store management system
int main() {
    struct Inventory inventory;
    initInventory(&inventory);

    int choice;
    do {
        printf("\nMedical Store Management System\n");
        printf("1. Add new item\n");
        printf("2. Display inventory\n");
        printf("3. Update inventory quantity\n");
        printf("4. Calculate total cost\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                char name[50];
                int quantity;
                float price;
                printf("Enter item name: ");
                scanf("%s", name);
                printf("Enter item quantity: ");
                scanf("%d", &quantity);
                printf("Enter item price: $");
                scanf("%f", &price);
                addItem(&inventory, name, quantity, price);
                break;
            case 2:
                displayInventory(&inventory);
                break;
            case 3:
                printf("Enter quantity to update: ");
                scanf("%d", &quantity);
                updateQuantity(&inventory, quantity);
                break;
            case 4:
                printf("Enter quantity: ");
                scanf("%d", &quantity);
                printf("Total cost: $%.2f\n", calculateTotalCost(&inventory, quantity));
                break;
            case 5:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice!= 5);

    return 0;
}