//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: protected
/*
 * Medical Store Management System
 *
 * This program is an example of a protected style program in C that manages the inventory of a medical store.
 * It uses a struct to store information about the medications and uses functions to perform various tasks.
 *
 * Author: [Your Name]
 * Date: [Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to store information about a medication
typedef struct {
    char name[30];
    char type[30];
    int quantity;
    double price;
} Medication;

// Function to add a medication to the inventory
void addMedication(Medication *medications, int *numMedications, char *name, char *type, int quantity, double price) {
    // Check if the inventory is full
    if (*numMedications == 30) {
        printf("Inventory is full. Cannot add more medications.\n");
        return;
    }

    // Add the medication to the inventory
    strcpy(medications[*numMedications].name, name);
    strcpy(medications[*numMedications].type, type);
    medications[*numMedications].quantity = quantity;
    medications[*numMedications].price = price;
    (*numMedications)++;
}

// Function to remove a medication from the inventory
void removeMedication(Medication *medications, int *numMedications, char *name) {
    // Check if the medication exists in the inventory
    int index = -1;
    for (int i = 0; i < *numMedications; i++) {
        if (strcmp(medications[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the medication exists, remove it from the inventory
    if (index != -1) {
        for (int i = index; i < *numMedications - 1; i++) {
            medications[i] = medications[i + 1];
        }
        (*numMedications)--;
    }
}

// Function to display the inventory
void displayInventory(Medication *medications, int numMedications) {
    printf("Inventory:\n");
    for (int i = 0; i < numMedications; i++) {
        printf("%s %s %d %f\n", medications[i].name, medications[i].type, medications[i].quantity, medications[i].price);
    }
}

// Function to update the quantity of a medication
void updateQuantity(Medication *medications, int numMedications, char *name, int quantity) {
    // Check if the medication exists in the inventory
    int index = -1;
    for (int i = 0; i < numMedications; i++) {
        if (strcmp(medications[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the medication exists, update its quantity
    if (index != -1) {
        medications[index].quantity = quantity;
    }
}

int main() {
    // Initialize the inventory
    Medication medications[30];
    int numMedications = 0;

    // Add some medications to the inventory
    addMedication(medications, &numMedications, "Paracetamol", "Tablet", 100, 10.00);
    addMedication(medications, &numMedications, "Ibuprofen", "Tablet", 50, 15.00);
    addMedication(medications, &numMedications, "Antibiotic Ointment", "Ointment", 100, 20.00);

    // Remove a medication from the inventory
    removeMedication(medications, &numMedications, "Paracetamol");

    // Update the quantity of a medication
    updateQuantity(medications, numMedications, "Ibuprofen", 75);

    // Display the inventory
    displayInventory(medications, numMedications);

    return 0;
}