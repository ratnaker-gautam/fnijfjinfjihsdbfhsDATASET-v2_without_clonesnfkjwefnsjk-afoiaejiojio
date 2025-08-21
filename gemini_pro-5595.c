//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store medicine details
typedef struct medicine {
    int id;
    char name[50];
    float price;
    int quantity;
} medicine;

// Function to add a new medicine to the inventory
void addMedicine(medicine *inventory, int *count) {
    printf("Enter medicine ID: ");
    scanf("%d", &inventory[*count].id);
    printf("Enter medicine name: ");
    scanf(" %[^\n]%*c", inventory[*count].name);
    printf("Enter medicine price: ");
    scanf("%f", &inventory[*count].price);
    printf("Enter medicine quantity: ");
    scanf("%d", &inventory[*count].quantity);
    (*count)++;
}

// Function to search for a medicine in the inventory by ID
int searchMedicineByID(medicine *inventory, int count, int id) {
    for (int i = 0; i < count; i++) {
        if (inventory[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Function to search for a medicine in the inventory by name
int searchMedicineByName(medicine *inventory, int count, char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to display the details of a medicine
void displayMedicine(medicine medicine) {
    printf("Medicine ID: %d\n", medicine.id);
    printf("Medicine Name: %s\n", medicine.name);
    printf("Medicine Price: %.2f\n", medicine.price);
    printf("Medicine Quantity: %d\n", medicine.quantity);
}

// Function to update the quantity of a medicine
void updateMedicineQuantity(medicine *inventory, int count, int id, int newQuantity) {
    int index = searchMedicineByID(inventory, count, id);
    if (index != -1) {
        inventory[index].quantity = newQuantity;
        printf("Medicine quantity updated successfully.\n");
    } else {
        printf("Medicine not found.\n");
    }
}

// Function to delete a medicine from the inventory
void deleteMedicine(medicine *inventory, int *count, int id) {
    int index = searchMedicineByID(inventory, *count, id);
    if (index != -1) {
        for (int i = index; i < *count - 1; i++) {
            inventory[i] = inventory[i + 1];
        }
        (*count)--;
        printf("Medicine deleted successfully.\n");
    } else {
        printf("Medicine not found.\n");
    }
}

// Function to display the entire inventory
void displayInventory(medicine *inventory, int count) {
    printf("Inventory:\n");
    for (int i = 0; i < count; i++) {
        displayMedicine(inventory[i]);
        printf("\n");
    }
}

// Function to generate a bill for the customer
void generateBill(medicine *inventory, int count) {
    int customerID;
    char customerName[50];
    int totalAmount = 0;

    printf("Enter customer ID: ");
    scanf("%d", &customerID);
    printf("Enter customer name: ");
    scanf(" %[^\n]%*c", customerName);

    printf("\n");
    printf("Customer ID: %d\n", customerID);
    printf("Customer Name: %s\n", customerName);
    printf("\n");

    printf("Medicine ID  Medicine Name  Quantity  Price  Amount\n");
    for (int i = 0; i < count; i++) {
        int quantity;
        printf("%-12d  %-15s  ", inventory[i].id, inventory[i].name);
        printf("%-8d  ", inventory[i].quantity);
        printf("%.2f  ", inventory[i].price);
        quantity = inventory[i].quantity;
        totalAmount += inventory[i].price * quantity;
        printf("%.2f\n", inventory[i].price * quantity);
    }

    printf("\n");
    printf("Total Amount: %.2f\n", totalAmount);
}

// Main function
int main() {
    // Initialize the inventory with a maximum capacity of 100 medicines
    medicine inventory[100];
    int count = 0;

    // Display the main menu
    int choice;
    do {
        printf("****************************************\n");
        printf("** Medical Store Management System **\n");
        printf("****************************************\n");
        printf("1. Add a new medicine\n");
        printf("2. Search for a medicine by ID\n");
        printf("3. Search for a medicine by name\n");
        printf("4. Display the details of a medicine\n");
        printf("5. Update the quantity of a medicine\n");
        printf("6. Delete a medicine\n");
        printf("7. Display the entire inventory\n");
        printf("8. Generate a bill\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected operation
        switch (choice) {
            case 1:
                addMedicine(inventory, &count);
                break;
            case 2:
                int id;
                printf("Enter medicine ID: ");
                scanf("%d", &id);
                int index = searchMedicineByID(inventory, count, id);
                if (index != -1) {
                    displayMedicine(inventory[index]);
                } else {
                    printf("Medicine not found.\n");
                }
                break;
            case 3:
                char name[50];
                printf("Enter medicine name: ");
                scanf(" %[^\n]%*c", name);
                index = searchMedicineByName(inventory, count, name);
                if (index != -1) {
                    displayMedicine(inventory[index]);
                } else {
                    printf("Medicine not found.\n");
                }
                break;
            case 4:
                printf("Enter medicine ID: ");
                scanf("%d", &id);
                index = searchMedicineByID(inventory, count, id);
                if (index != -1) {
                    displayMedicine(inventory[index]);
                } else {
                    printf("Medicine not found.\n");
                }
                break;
            case 5:
                printf("Enter medicine ID: ");
                scanf("%d", &id);
                printf("Enter new quantity: ");
                scanf("%d", &index);
                updateMedicineQuantity(inventory, count, id, index);
                break;
            case 6:
                printf("Enter medicine ID: ");
                scanf("%d", &id);
                deleteMedicine(inventory, &count, id);
                break;
            case 7:
                displayInventory(inventory, count);
                break;
            case 8:
                generateBill(inventory, count);
                break;
            case 9:
                printf("Exiting the system...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 9);

    return 0;
}