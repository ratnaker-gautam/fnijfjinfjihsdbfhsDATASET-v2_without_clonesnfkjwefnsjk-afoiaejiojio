//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store medicine details
typedef struct medicine {
    char name[50];
    float price;
    int quantity;
} medicine;

// Function to add a new medicine to the inventory
void addMedicine(medicine *inventory, int *count) {
    char name[50];
    float price;
    int quantity;

    // Get the medicine details from the user
    printf("Enter the name of the medicine: ");
    scanf("%s", name);
    printf("Enter the price of the medicine: ");
    scanf("%f", &price);
    printf("Enter the quantity of the medicine: ");
    scanf("%d", &quantity);

    // Add the medicine to the inventory
    strcpy(inventory[*count].name, name);
    inventory[*count].price = price;
    inventory[*count].quantity = quantity;

    // Increment the count of medicines in the inventory
    (*count)++;
}

// Function to search for a medicine in the inventory
int searchMedicine(medicine *inventory, int count, char *name) {
    int i;

    // Search for the medicine in the inventory
    for (i = 0; i < count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return i;
        }
    }

    // Return -1 if the medicine is not found
    return -1;
}

// Function to update the quantity of a medicine in the inventory
void updateMedicine(medicine *inventory, int count, char *name, int quantity) {
    int index;

    // Search for the medicine in the inventory
    index = searchMedicine(inventory, count, name);

    // If the medicine is found, update the quantity
    if (index != -1) {
        inventory[index].quantity = quantity;
    } else {
        printf("Medicine not found!\n");
    }
}

// Function to display the inventory of medicines
void displayInventory(medicine *inventory, int count) {
    int i;

    // Display the header
    printf("Name\t\tPrice\t\tQuantity\n");

    // Display the details of each medicine
    for (i = 0; i < count; i++) {
        printf("%s\t\t%.2f\t\t%d\n", inventory[i].name, inventory[i].price, inventory[i].quantity);
    }
}

// Function to delete a medicine from the inventory
void deleteMedicine(medicine *inventory, int *count, char *name) {
    int index;

    // Search for the medicine in the inventory
    index = searchMedicine(inventory, *count, name);

    // If the medicine is found, delete it from the inventory
    if (index != -1) {
        int i;

        // Shift the medicines after the deleted medicine to the left
        for (i = index; i < *count - 1; i++) {
            inventory[i] = inventory[i + 1];
        }

        // Decrement the count of medicines in the inventory
        (*count)--;
    } else {
        printf("Medicine not found!\n");
    }
}

// Main function
int main() {
    int choice;
    int count = 0;
    medicine inventory[100];

    // Display the menu of options
    while (1) {
        printf("\n1. Add a new medicine\n2. Search for a medicine\n3. Update the quantity of a medicine\n4. Display the inventory of medicines\n5. Delete a medicine\n6. Exit\n\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected operation
        switch (choice) {
            case 1:
                addMedicine(inventory, &count);
                break;
            case 2:
                char name[50];
                printf("Enter the name of the medicine to search for: ");
                scanf("%s", name);
                int index = searchMedicine(inventory, count, name);
                if (index != -1) {
                    printf("Medicine found! Name: %s, Price: %.2f, Quantity: %d\n", inventory[index].name, inventory[index].price, inventory[index].quantity);
                } else {
                    printf("Medicine not found!\n");
                }
                break;
            case 3:
                char name1[50];
                int quantity;
                printf("Enter the name of the medicine to update: ");
                scanf("%s", name1);
                printf("Enter the new quantity: ");
                scanf("%d", &quantity);
                updateMedicine(inventory, count, name1, quantity);
                break;
            case 4:
                displayInventory(inventory, count);
                break;
            case 5:
                char name2[50];
                printf("Enter the name of the medicine to delete: ");
                scanf("%s", name2);
                deleteMedicine(inventory, &count, name2);
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice! Please enter a number between 1 and 6.\n");
        }
    }

    return 0;
}