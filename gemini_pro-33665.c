//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store medicine details
typedef struct medicine {
    int id;
    char name[50];
    char manufacturer[50];
    float price;
    int quantity;
} medicine;

// Function to add a new medicine to the inventory
void addMedicine(medicine *inventory, int *count) {
    // Get the medicine details from the user
    printf("Enter medicine ID: ");
    scanf("%d", &inventory[*count].id);
    printf("Enter medicine name: ");
    scanf("%s", inventory[*count].name);
    printf("Enter medicine manufacturer: ");
    scanf("%s", inventory[*count].manufacturer);
    printf("Enter medicine price: ");
    scanf("%f", &inventory[*count].price);
    printf("Enter medicine quantity: ");
    scanf("%d", &inventory[*count].quantity);

    // Increment the count of medicines in the inventory
    (*count)++;
}

// Function to search for a medicine in the inventory
int searchMedicine(medicine *inventory, int count, int id) {
    // Linear search for the medicine with the given ID
    for (int i = 0; i < count; i++) {
        if (inventory[i].id == id) {
            return i;
        }
    }

    // Return -1 if the medicine is not found
    return -1;
}

// Function to update the details of a medicine in the inventory
void updateMedicine(medicine *inventory, int count, int id) {
    // Search for the medicine with the given ID
    int index = searchMedicine(inventory, count, id);

    // If the medicine is found, update its details
    if (index != -1) {
        printf("Enter new medicine name: ");
        scanf("%s", inventory[index].name);
        printf("Enter new medicine manufacturer: ");
        scanf("%s", inventory[index].manufacturer);
        printf("Enter new medicine price: ");
        scanf("%f", &inventory[index].price);
        printf("Enter new medicine quantity: ");
        scanf("%d", &inventory[index].quantity);
    } else {
        printf("Medicine not found!\n");
    }
}

// Function to delete a medicine from the inventory
void deleteMedicine(medicine *inventory, int *count, int id) {
    // Search for the medicine with the given ID
    int index = searchMedicine(inventory, *count, id);

    // If the medicine is found, delete it
    if (index != -1) {
        // Shift the medicines after the deleted medicine to the left
        for (int i = index; i < *count - 1; i++) {
            inventory[i] = inventory[i + 1];
        }

        // Decrement the count of medicines in the inventory
        (*count)--;
    } else {
        printf("Medicine not found!\n");
    }
}

// Function to display the inventory of medicines
void displayInventory(medicine *inventory, int count) {
    // Print the header of the inventory table
    printf("| ID | Name | Manufacturer | Price | Quantity |\n");
    printf("|---|---|---|---|---|\n");

    // Print the details of each medicine in the inventory
    for (int i = 0; i < count; i++) {
        printf("| %d | %s | %s | %.2f | %d |\n", inventory[i].id, inventory[i].name, inventory[i].manufacturer, inventory[i].price, inventory[i].quantity);
    }
}

// Main function
int main() {
    // Initialize the inventory of medicines
    medicine inventory[100];
    int count = 0;

    // Display the menu options to the user
    int choice;
    do {
        printf("\n\nMedical Store Management System\n");
        printf("1. Add a new medicine\n");
        printf("2. Search for a medicine\n");
        printf("3. Update the details of a medicine\n");
        printf("4. Delete a medicine\n");
        printf("5. Display the inventory of medicines\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                addMedicine(inventory, &count);
                break;
            case 2:
                int id;
                printf("Enter the ID of the medicine to search for: ");
                scanf("%d", &id);
                int index = searchMedicine(inventory, count, id);
                if (index != -1) {
                    printf("Medicine found!\n");
                    printf("Name: %s\n", inventory[index].name);
                    printf("Manufacturer: %s\n", inventory[index].manufacturer);
                    printf("Price: %.2f\n", inventory[index].price);
                    printf("Quantity: %d\n", inventory[index].quantity);
                } else {
                    printf("Medicine not found!\n");
                }
                break;
            case 3:
                printf("Enter the ID of the medicine to update: ");
                scanf("%d", &id);
                updateMedicine(inventory, count, id);
                break;
            case 4:
                printf("Enter the ID of the medicine to delete: ");
                scanf("%d", &id);
                deleteMedicine(inventory, &count, id);
                break;
            case 5:
                displayInventory(inventory, count);
                break;
            case 6:
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 6);

    return 0;
}