//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} medicine;

int main() {
    // Initialize the medical store
    medicine store[100];
    int num_medicines = 0;

    // Add some medicines to the store
    strcpy(store[0].name, "Paracetamol");
    store[0].quantity = 100;
    store[0].price = 10.0;

    strcpy(store[1].name, "Ibuprofen");
    store[1].quantity = 50;
    store[1].price = 15.0;

    strcpy(store[2].name, "Aspirin");
    store[2].quantity = 25;
    store[2].price = 20.0;

    // Run the medical store management system
    int choice;
    do {
        // Display the menu
        printf("1. Add a new medicine\n");
        printf("2. Delete a medicine\n");
        printf("3. Update a medicine\n");
        printf("4. Search for a medicine\n");
        printf("5. Display all medicines\n");
        printf("6. Exit\n");

        // Get the user's choice
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                // Add a new medicine
                add_medicine(store, &num_medicines);
                break;
            case 2:
                // Delete a medicine
                delete_medicine(store, &num_medicines);
                break;
            case 3:
                // Update a medicine
                update_medicine(store, num_medicines);
                break;
            case 4:
                // Search for a medicine
                search_medicine(store, num_medicines);
                break;
            case 5:
                // Display all medicines
                display_medicines(store, num_medicines);
                break;
            case 6:
                // Exit the program
                printf("Thank you for using the medical store management system.\n");
                break;
            default:
                // Invalid choice
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

// Function to add a new medicine to the store
void add_medicine(medicine store[], int *num_medicines) {
    // Get the medicine's name, quantity, and price
    printf("Enter the medicine's name: ");
    scanf("%s", store[*num_medicines].name);

    printf("Enter the medicine's quantity: ");
    scanf("%d", &store[*num_medicines].quantity);

    printf("Enter the medicine's price: ");
    scanf("%f", &store[*num_medicines].price);

    // Increment the number of medicines in the store
    (*num_medicines)++;
}

// Function to delete a medicine from the store
void delete_medicine(medicine store[], int *num_medicines) {
    // Get the name of the medicine to be deleted
    char name[50];
    printf("Enter the name of the medicine to be deleted: ");
    scanf("%s", name);

    // Find the index of the medicine to be deleted
    int index = -1;
    for (int i = 0; i < *num_medicines; i++) {
        if (strcmp(store[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the medicine was not found, display an error message
    if (index == -1) {
        printf("Medicine not found.\n");
        return;
    }

    // Shift the remaining medicines down one index
    for (int i = index; i < *num_medicines - 1; i++) {
        store[i] = store[i + 1];
    }

    // Decrement the number of medicines in the store
    (*num_medicines)--;
}

// Function to update a medicine in the store
void update_medicine(medicine store[], int num_medicines) {
    // Get the name of the medicine to be updated
    char name[50];
    printf("Enter the name of the medicine to be updated: ");
    scanf("%s", name);

    // Find the index of the medicine to be updated
    int index = -1;
    for (int i = 0; i < num_medicines; i++) {
        if (strcmp(store[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the medicine was not found, display an error message
    if (index == -1) {
        printf("Medicine not found.\n");
        return;
    }

    // Get the new quantity and price of the medicine
    printf("Enter the new quantity of the medicine: ");
    scanf("%d", &store[index].quantity);

    printf("Enter the new price of the medicine: ");
    scanf("%f", &store[index].price);
}

// Function to search for a medicine in the store
void search_medicine(medicine store[], int num_medicines) {
    // Get the name of the medicine to be searched for
    char name[50];
    printf("Enter the name of the medicine to be searched for: ");
    scanf("%s", name);

    // Find the index of the medicine to be searched for
    int index = -1;
    for (int i = 0; i < num_medicines; i++) {
        if (strcmp(store[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the medicine was not found, display an error message
    if (index == -1) {
        printf("Medicine not found.\n");
        return;
    }

    // Display the medicine's details
    printf("Medicine found:\n");
    printf("Name: %s\n", store[index].name);
    printf("Quantity: %d\n", store[index].quantity);
    printf("Price: %f\n", store[index].price);
}

// Function to display all medicines in the store
void display_medicines(medicine store[], int num_medicines) {
    // Display the header
    printf("Medicines in the store:\n");
    printf("----------------------\n");
    printf("Name\tQuantity\tPrice\n");

    // Display the details of each medicine
    for (int i = 0; i < num_medicines; i++) {
        printf("%s\t%d\t%.2f\n", store[i].name, store[i].quantity, store[i].price);
    }
}