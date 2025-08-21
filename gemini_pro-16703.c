//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store medicine details
typedef struct medicine {
    char name[50];
    char company[50];
    int quantity;
    float price;
} medicine;

// Function to add a new medicine to the inventory
void add_medicine(medicine *inventory, int *count) {
    printf("Enter medicine name: ");
    scanf(" %[^\n]%*c", inventory[*count].name);
    printf("Enter medicine company: ");
    scanf(" %[^\n]%*c", inventory[*count].company);
    printf("Enter medicine quantity: ");
    scanf("%d", &inventory[*count].quantity);
    printf("Enter medicine price: ");
    scanf("%f", &inventory[*count].price);
    (*count)++;
}

// Function to search for a medicine in the inventory
medicine *search_medicine(medicine *inventory, int count, char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return &inventory[i];
        }
    }
    return NULL;
}

// Function to display the inventory
void display_inventory(medicine *inventory, int count) {
    printf("\n%-20s%-20s%-10s%-10s\n\n", "Name", "Company", "Quantity", "Price");
    for (int i = 0; i < count; i++) {
        printf("%-20s%-20s%-10d%-10.2f\n", inventory[i].name, inventory[i].company, inventory[i].quantity, inventory[i].price);
    }
}

// Function to update the quantity of a medicine
void update_quantity(medicine *inventory, int count, char *name, int quantity) {
    medicine *med = search_medicine(inventory, count, name);
    if (med != NULL) {
        med->quantity = quantity;
    } else {
        printf("Medicine not found!\n");
    }
}

// Function to delete a medicine from the inventory
void delete_medicine(medicine *inventory, int *count, char *name) {
    int index = -1;
    for (int i = 0; i < *count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index != -1) {
        for (int i = index; i < *count - 1; i++) {
            inventory[i] = inventory[i + 1];
        }
        (*count)--;
    } else {
        printf("Medicine not found!\n");
    }
}

// Main function
int main() {
    // Initialize the inventory with a capacity of 100 medicines
    medicine inventory[100];
    int count = 0;

    // Display the menu
    while (1) {
        printf("\n\nMedical Store Management System\n\n");
        printf("1. Add a new medicine\n");
        printf("2. Search for a medicine\n");
        printf("3. Display the inventory\n");
        printf("4. Update the quantity of a medicine\n");
        printf("5. Delete a medicine\n");
        printf("6. Exit\n");
        printf("\nEnter your choice: ");
        int choice;
        scanf("%d", &choice);

        // Perform the selected operation
        switch (choice) {
            case 1:
                add_medicine(inventory, &count);
                break;
            case 2:
                char name[50];
                printf("Enter medicine name: ");
                scanf(" %[^\n]%*c", name);
                medicine *med = search_medicine(inventory, count, name);
                if (med != NULL) {
                    printf("\nMedicine found:\n");
                    printf("%-20s%-20s%-10s%-10s\n", "Name", "Company", "Quantity", "Price");
                    printf("%-20s%-20s%-10d%-10.2f\n", med->name, med->company, med->quantity, med->price);
                } else {
                    printf("Medicine not found!\n");
                }
                break;
            case 3:
                display_inventory(inventory, count);
                break;
            case 4:
                char name1[50];
                printf("Enter medicine name: ");
                scanf(" %[^\n]%*c", name1);
                int quantity;
                printf("Enter new quantity: ");
                scanf("%d", &quantity);
                update_quantity(inventory, count, name1, quantity);
                break;
            case 5:
                char name2[50];
                printf("Enter medicine name: ");
                scanf(" %[^\n]%*c", name2);
                delete_medicine(inventory, &count, name2);
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}