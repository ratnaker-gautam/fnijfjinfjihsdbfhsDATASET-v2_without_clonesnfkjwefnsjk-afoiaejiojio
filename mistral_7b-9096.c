//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: realistic
#include <stdio.h>
#include <string.h>

#define MAX_MEDICINES 50
#define MAX_SUPPLIERS 10

// Medicine struct
typedef struct {
    char name[50];
    float price;
    int quantity;
} Medicine;

// Supplier struct
typedef struct {
    char name[50];
    char contact[20];
} Supplier;

// Global variables
Medicine medicines[MAX_MEDICINES];
Supplier suppliers[MAX_SUPPLIERS];

void initMedicines() {
    strcpy(medicines[0].name, "Paracetamol");
    medicines[0].price = 5.0;
    medicines[0].quantity = 20;

    strcpy(medicines[1].name, "Ibuprofen");
    medicines[1].price = 7.0;
    medicines[1].quantity = 15;

    // Add more medicines here
}

void initSuppliers() {
    strcpy(suppliers[0].name, "ABC Pharma");
    strcpy(suppliers[0].contact, "+91 1234567890");

    strcpy(suppliers[1].name, "XYZ Healthcare");
    strcpy(suppliers[1].contact, "+91 2345678901");

    // Add more suppliers here
}

void displayMedicines() {
    int i;
    printf("\nAvailable Medicines:\n");
    for (i = 0; i < MAX_MEDICINES; i++) {
        printf("%d. %s - Rs.%.2f - Quantity: %d\n", i+1, medicines[i].name, medicines[i].price, medicines[i].quantity);
    }
}

void sellMedicine(char* medicineName, int quantity) {
    int i;
    for (i = 0; i < MAX_MEDICINES; i++) {
        if (strcmp(medicines[i].name, medicineName) == 0) {
            if (medicines[i].quantity >= quantity) {
                medicines[i].quantity -= quantity;
                printf("Sold %d %s successfully.\n", quantity, medicineName);
                break;
            } else {
                printf("Insufficient quantity for %s.\n", medicineName);
            }
        }
    }
}

int main() {
    int choice;

    initMedicines();
    initSuppliers();

    while (1) {
        displayMedicines();
        printf("\n1. Sell Medicine\n2. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char medicineName[50];
            int quantity;
            printf("Enter the name of the medicine: ");
            scanf("%s", medicineName);
            printf("Enter the quantity to sell: ");
            scanf("%d", &quantity);
            sellMedicine(medicineName, quantity);
        } else {
            printf("Exiting...\n");
            break;
        }
    }

    return 0;
}