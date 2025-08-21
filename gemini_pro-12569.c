//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a medicine
typedef struct Medicine {
    char name[50];
    float price;
    int quantity;
} Medicine;

// Function to add a medicine to the store
void addMedicine(Medicine *store, int *num_medicines, char *name, float price, int quantity) {
    // Check if the medicine already exists
    for (int i = 0; i < *num_medicines; i++) {
        if (strcmp(store[i].name, name) == 0) {
            printf("Medicine already exists!\n");
            return;
        }
    }

    // Add the medicine to the store
    strcpy(store[*num_medicines].name, name);
    store[*num_medicines].price = price;
    store[*num_medicines].quantity = quantity;

    // Increment the number of medicines in the store
    (*num_medicines)++;
}

// Function to sell a medicine from the store
void sellMedicine(Medicine *store, int *num_medicines, char *name, int quantity) {
    // Check if the medicine exists
    int found = 0;
    for (int i = 0; i < *num_medicines; i++) {
        if (strcmp(store[i].name, name) == 0) {
            found = 1;

            // Check if the quantity requested is available
            if (store[i].quantity >= quantity) {
                // Deduct the quantity from the store
                store[i].quantity -= quantity;

                // Calculate the total price
                float total_price = store[i].price * quantity;

                // Print the receipt
                printf("Medicine sold: %s\n", store[i].name);
                printf("Quantity sold: %d\n", quantity);
                printf("Total price: %.2f\n", total_price);
            } else {
                printf("Insufficient quantity available!\n");
            }

            break;
        }
    }

    // If the medicine was not found, print an error message
    if (!found) {
        printf("Medicine not found!\n");
    }
}

// Function to print the inventory of the store
void printInventory(Medicine *store, int num_medicines) {
    printf("Inventory:\n");
    for (int i = 0; i < num_medicines; i++) {
        printf("%s %.2f %d\n", store[i].name, store[i].price, store[i].quantity);
    }
}

// Main function
int main() {
    // Create an array of medicines
    Medicine store[100];

    // Initialize the number of medicines in the store
    int num_medicines = 0;

    // Add some medicines to the store
    addMedicine(store, &num_medicines, "Paracetamol", 10.0, 100);
    addMedicine(store, &num_medicines, "Ibuprofen", 15.0, 50);
    addMedicine(store, &num_medicines, "Aspirin", 5.0, 200);

    // Sell some medicines from the store
    sellMedicine(store, &num_medicines, "Paracetamol", 20);
    sellMedicine(store, &num_medicines, "Ibuprofen", 10);

    // Print the inventory of the store
    printInventory(store, num_medicines);

    return 0;
}