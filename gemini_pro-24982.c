//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of medicines in the store
#define MAX_MEDICINES 100

// Define the structure of a medicine
typedef struct Medicine {
    char name[50];
    char manufacturer[50];
    float price;
    int quantity;
} Medicine;

// Define the structure of the medical store
typedef struct MedicalStore {
    Medicine medicines[MAX_MEDICINES];
    int num_medicines;
} MedicalStore;

// Function to add a new medicine to the store
void add_medicine(MedicalStore *store, Medicine medicine) {
    // Check if the store is full
    if (store->num_medicines == MAX_MEDICINES) {
        printf("Error: The store is full!\n");
        return;
    }

    // Add the medicine to the store
    store->medicines[store->num_medicines] = medicine;
    store->num_medicines++;
}

// Function to sell a medicine from the store
void sell_medicine(MedicalStore *store, char *name, int quantity) {
    // Find the medicine in the store
    int index = -1;
    for (int i = 0; i < store->num_medicines; i++) {
        if (strcmp(store->medicines[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the medicine was found
    if (index == -1) {
        printf("Error: The medicine was not found!\n");
        return;
    }

    // Check if the store has enough quantity of the medicine
    if (store->medicines[index].quantity < quantity) {
        printf("Error: The store does not have enough quantity of the medicine!\n");
        return;
    }

    // Sell the medicine from the store
    store->medicines[index].quantity -= quantity;
}

// Function to print the inventory of the store
void print_inventory(MedicalStore store) {
    printf("Inventory of the medical store:\n");
    printf("-----------------------------------------------------------------------------------\n");
    printf("| Name | Manufacturer | Price | Quantity |\n");
    printf("-----------------------------------------------------------------------------------\n");
    for (int i = 0; i < store.num_medicines; i++) {
        printf("| %-50s | %-50s | %-6.2f | %-8d |\n", store.medicines[i].name, store.medicines[i].manufacturer, store.medicines[i].price, store.medicines[i].quantity);
    }
    printf("-----------------------------------------------------------------------------------\n");
}

// Main function
int main() {
    // Create a medical store
    MedicalStore store;
    store.num_medicines = 0;

    // Add some medicines to the store
    Medicine medicine1 = {"Paracetamol", "Cipla", 10.00, 100};
    add_medicine(&store, medicine1);
    Medicine medicine2 = {"Ibuprofen", "Advil", 15.00, 50};
    add_medicine(&store, medicine2);
    Medicine medicine3 = {"Amoxicillin", "Pfizer", 20.00, 25};
    add_medicine(&store, medicine3);

    // Sell some medicines from the store
    sell_medicine(&store, "Paracetamol", 20);
    sell_medicine(&store, "Ibuprofen", 10);

    // Print the inventory of the store
    print_inventory(store);

    return 0;
}