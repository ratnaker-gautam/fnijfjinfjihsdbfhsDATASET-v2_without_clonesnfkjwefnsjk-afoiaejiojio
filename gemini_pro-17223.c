//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store medicine details
typedef struct Medicine {
    int id;
    char name[50];
    float price;
    int quantity;
} Medicine;

// Function to add a new medicine
void addMedicine(Medicine *medicines, int *numMedicines) {
    // Get medicine details from user
    printf("Enter medicine ID: ");
    scanf("%d", &medicines[*numMedicines].id);
    printf("Enter medicine name: ");
    scanf("%s", medicines[*numMedicines].name);
    printf("Enter medicine price: ");
    scanf("%f", &medicines[*numMedicines].price);
    printf("Enter medicine quantity: ");
    scanf("%d", &medicines[*numMedicines].quantity);

    // Increment the number of medicines
    (*numMedicines)++;
}

// Function to search for a medicine by ID
Medicine *searchMedicineById(Medicine *medicines, int numMedicines, int id) {
    for (int i = 0; i < numMedicines; i++) {
        if (medicines[i].id == id) {
            return &medicines[i];
        }
    }

    return NULL;
}

// Function to sell a medicine
void sellMedicine(Medicine *medicines, int *numMedicines) {
    int id;
    int quantity;

    // Get medicine ID and quantity from user
    printf("Enter medicine ID: ");
    scanf("%d", &id);
    printf("Enter quantity to sell: ");
    scanf("%d", &quantity);

    // Search for the medicine
    Medicine *medicine = searchMedicineById(medicines, *numMedicines, id);

    // If medicine not found, print error message
    if (medicine == NULL) {
        printf("Medicine not found.\n");
        return;
    }

    // Check if sufficient quantity is available
    if (medicine->quantity < quantity) {
        printf("Insufficient quantity available.\n");
        return;
    }

    // Update the medicine quantity
    medicine->quantity -= quantity;

    // Calculate the total price
    float total_price = medicine->price * quantity;

    // Print the invoice
    printf("Invoice:\n");
    printf("Medicine Name: %s\n", medicine->name);
    printf("Quantity: %d\n", quantity);
    printf("Total Price: %f\n", total_price);
}

// Function to display all medicines
void displayMedicines(Medicine *medicines, int numMedicines) {
    printf("List of Medicines:\n");
    for (int i = 0; i < numMedicines; i++) {
        printf("ID: %d\n", medicines[i].id);
        printf("Name: %s\n", medicines[i].name);
        printf("Price: %f\n", medicines[i].price);
        printf("Quantity: %d\n\n", medicines[i].quantity);
    }
}

// Main function
int main() {
    // Array to store medicines
    Medicine medicines[100];

    // Number of medicines in the store
    int numMedicines = 0;

    // Main menu
    int choice;
    do {
        printf("Medical Store Management System\n");
        printf("1. Add New Medicine\n");
        printf("2. Search Medicine by ID\n");
        printf("3. Sell Medicine\n");
        printf("4. Display All Medicines\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMedicine(medicines, &numMedicines);
                break;
            case 2:
                int id;
                printf("Enter medicine ID: ");
                scanf("%d", &id);
                Medicine *medicine = searchMedicineById(medicines, numMedicines, id);
                if (medicine == NULL) {
                    printf("Medicine not found.\n");
                } else {
                    printf("Medicine ID: %d\n", medicine->id);
                    printf("Medicine Name: %s\n", medicine->name);
                    printf("Medicine Price: %f\n", medicine->price);
                    printf("Medicine Quantity: %d\n", medicine->quantity);
                }
                break;
            case 3:
                sellMedicine(medicines, &numMedicines);
                break;
            case 4:
                displayMedicines(medicines, numMedicines);
                break;
            case 5:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}