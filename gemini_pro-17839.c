//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store medicine details
typedef struct medicine {
    char name[50];
    char brand[50];
    int quantity;
    float price;
    float discount;
} medicine;

// Function to add a new medicine
void addMedicine(medicine *med) {
    printf("Enter medicine name: ");
    scanf(" %s", med->name);
    printf("Enter medicine brand: ");
    scanf(" %s", med->brand);
    printf("Enter medicine quantity: ");
    scanf(" %d", &med->quantity);
    printf("Enter medicine price: ");
    scanf(" %f", &med->price);
    printf("Enter medicine discount: ");
    scanf(" %f", &med->discount);
}

// Function to display medicine details
void displayMedicine(medicine *med) {
    printf("\nMedicine Name: %s", med->name);
    printf("\nMedicine Brand: %s", med->brand);
    printf("\nMedicine Quantity: %d", med->quantity);
    printf("\nMedicine Price: %.2f", med->price);
    printf("\nMedicine Discount: %.2f%%\n", med->discount);
}

// Function to search for a medicine by name
medicine *searchMedicine(medicine *medList, char *name, int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(medList[i].name, name) == 0) {
            return &medList[i];
        }
    }
    return NULL;
}

// Function to update medicine details
void updateMedicine(medicine *med) {
    int choice;
    do {
        printf("\nWhich field do you want to update?\n");
        printf("1. Name\n2. Brand\n3. Quantity\n4. Price\n5. Discount\n6. Exit\n");
        printf("Enter your choice: ");
        scanf(" %d", &choice);

        switch (choice) {
            case 1:
                printf("Enter new medicine name: ");
                scanf(" %s", med->name);
                break;
            case 2:
                printf("Enter new medicine brand: ");
                scanf(" %s", med->brand);
                break;
            case 3:
                printf("Enter new medicine quantity: ");
                scanf(" %d", &med->quantity);
                break;
            case 4:
                printf("Enter new medicine price: ");
                scanf(" %f", &med->price);
                break;
            case 5:
                printf("Enter new medicine discount: ");
                scanf(" %f", &med->discount);
                break;
        }
    } while (choice != 6);
}

// Function to delete a medicine
void deleteMedicine(medicine *medList, int *size) {
    char name[50];
    printf("Enter medicine name to delete: ");
    scanf(" %s", name);

    // Search for the medicine
    medicine *med = searchMedicine(medList, name, *size);

    if (med != NULL) {
        // Shift the elements after the deleted medicine to the left
        for (int i = med - medList; i < *size - 1; i++) {
            medList[i] = medList[i + 1];
        }

        // Decrement the size of the array
        (*size)--;
        printf("Medicine deleted successfully!\n");
    } else {
        printf("Medicine not found!\n");
    }
}

// Function to calculate the total bill
float calculateBill(medicine *medList, int size) {
    float total = 0;
    for (int i = 0; i < size; i++) {
        // Calculate the discounted price for each medicine
        float discountedPrice = medList[i].price * (1 - medList[i].discount / 100);

        // Add the discounted price to the total bill
        total += discountedPrice * medList[i].quantity;
    }
    return total;
}

// Function to display the menu and take user input
int menu() {
    int choice;
    printf("\n**** Medical Store Management System ****\n");
    printf("1. Add a new medicine\n");
    printf("2. Display medicine details\n");
    printf("3. Search for a medicine\n");
    printf("4. Update medicine details\n");
    printf("5. Delete a medicine\n");
    printf("6. Calculate total bill\n");
    printf("7. Exit\n");
    printf("Enter your choice: ");
    scanf(" %d", &choice);
    return choice;
}

// Main function
int main() {
    // Array to store the list of medicines
    medicine medList[100];

    // Variable to store the size of the array
    int size = 0;

    int choice;
    do {
        choice = menu();

        switch (choice) {
            case 1:
                addMedicine(&medList[size]);
                size++;
                break;
            case 2:
                for (int i = 0; i < size; i++) {
                    displayMedicine(&medList[i]);
                }
                break;
            case 3:
                char name[50];
                printf("Enter medicine name to search: ");
                scanf(" %s", name);
                medicine *med = searchMedicine(medList, name, size);
                if (med != NULL) {
                    displayMedicine(med);
                } else {
                    printf("Medicine not found!\n");
                }
                break;
            case 4:
                printf("Enter medicine name to update: ");
                scanf(" %s", name);
                med = searchMedicine(medList, name, size);
                if (med != NULL) {
                    updateMedicine(med);
                } else {
                    printf("Medicine not found!\n");
                }
                break;
            case 5:
                deleteMedicine(medList, &size);
                break;
            case 6:
                float total = calculateBill(medList, size);
                printf("\nTotal bill: %.2f\n", total);
                break;
        }
    } while (choice != 7);

    return 0;
}