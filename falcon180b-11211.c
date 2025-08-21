//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a medicine
typedef struct {
    char name[50];
    char type[50];
    float price;
    int quantity;
} Medicine;

// Function to add a medicine to the store
void addMedicine(Medicine store[], int size, int *count, char name[], char type[], float price, int quantity) {
    for (int i = 0; i < *count; i++) {
        if (strcmp(store[i].name, name) == 0) {
            printf("Medicine already exists in the store.\n");
            return;
        }
    }
    store[*count] = (Medicine) {
       .name = strdup(name),
       .type = strdup(type),
       .price = price,
       .quantity = quantity
    };
    (*count)++;
}

// Function to display all medicines in the store
void displayMedicines(Medicine store[], int count) {
    printf("Name\tType\tPrice\tQuantity\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%s\t%.2f\t%d\n", store[i].name, store[i].type, store[i].price, store[i].quantity);
    }
}

// Function to search for a medicine by name
int searchMedicineByName(Medicine store[], int count, char name[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(store[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to update the quantity of a medicine
void updateQuantity(Medicine store[], int count, int index, int quantity) {
    if (index >= 0 && index < count) {
        store[index].quantity += quantity;
    }
}

int main() {
    Medicine store[100];
    int count = 0;

    // Initialize the store with some medicines
    addMedicine(store, 100, &count, "Paracetamol", "Tablet", 0.50, 50);
    addMedicine(store, 100, &count, "Ibuprofen", "Tablet", 0.75, 30);
    addMedicine(store, 100, &count, "Amoxicillin", "Capsule", 1.50, 20);

    // Display all medicines in the store
    displayMedicines(store, count);

    // Search for a medicine by name
    int index = searchMedicineByName(store, count, "Ibuprofen");
    if (index >= 0) {
        printf("Found medicine: %s\n", store[index].name);
    } else {
        printf("Medicine not found.\n");
    }

    // Update the quantity of a medicine
    updateQuantity(store, count, index, 10);

    // Display all medicines in the store
    displayMedicines(store, count);

    return 0;
}