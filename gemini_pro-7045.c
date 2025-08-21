//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store the details of a medicine
typedef struct medicine {
    char name[50];
    float price;
    int quantity;
} medicine;

// Function to add a new medicine to the inventory
void addMedicine(medicine *inventory, int *size) {
    medicine newMedicine;
    printf("Enter the name of the medicine: ");
    scanf("%s", newMedicine.name);
    printf("Enter the price of the medicine: ");
    scanf("%f", &newMedicine.price);
    printf("Enter the quantity of the medicine: ");
    scanf("%d", &newMedicine.quantity);
    inventory[*size] = newMedicine;
    *size = *size + 1;
}

// Function to search for a medicine in the inventory
medicine* searchMedicine(medicine *inventory, int size, char *name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return &inventory[i];
        }
    }
    return NULL;
}

// Function to update the quantity of a medicine in the inventory
void updateQuantity(medicine *inventory, int size, char *name, int quantity) {
    medicine *medicine = searchMedicine(inventory, size, name);
    if (medicine != NULL) {
        medicine->quantity = quantity;
        printf("The quantity of the medicine has been updated.\n");
    } else {
        printf("The medicine does not exist in the inventory.\n");
    }
}

// Function to display the inventory
void displayInventory(medicine *inventory, int size) {
    printf("-----------------------------------------------\n");
    printf("Sr No.\tName\tPrice\tQuantity\n");
    printf("-----------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%d\t", i + 1);
        printf("%s\t\t", inventory[i].name);
        printf("%.2f\t", inventory[i].price);
        printf("%d\n", inventory[i].quantity);
    }
    printf("-----------------------------------------------\n");
}

// Function to main the program
int main() {
    medicine inventory[100];
    int size = 0;
    int choice;

    do {
        printf("\n-----------------------------------------------\n");
        printf("Welcome to the Medical Store Management System!\n");
        printf("-----------------------------------------------\n");
        printf("1. Add a new medicine\n");
        printf("2. Search for a medicine\n");
        printf("3. Update the quantity of a medicine\n");
        printf("4. Display the inventory\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMedicine(inventory, &size);
                break;
            case 2:
                char name[50];
                printf("Enter the name of the medicine you want to search for: ");
                scanf("%s", name);
                medicine *medicine = searchMedicine(inventory, size, name);
                if (medicine != NULL) {
                    printf("The medicine was found!\n");
                    printf("Name: %s\n", medicine->name);
                    printf("Price: %.2f\n", medicine->price);
                    printf("Quantity: %d\n", medicine->quantity);
                } else {
                    printf("The medicine was not found.\n");
                }
                break;
            case 3:
                char name1[50];
                int quantity;
                printf("Enter the name of the medicine you want to update the quantity of: ");
                scanf("%s", name1);
                printf("Enter the new quantity: ");
                scanf("%d", &quantity);
                updateQuantity(inventory, size, name1, quantity);
                break;
            case 4:
                displayInventory(inventory, size);
                break;
            case 5:
                printf("Thank you for using the Medical Store Management System!\n");
                break;
            default:
                printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }
    } while (choice != 5);

    return 0;
}