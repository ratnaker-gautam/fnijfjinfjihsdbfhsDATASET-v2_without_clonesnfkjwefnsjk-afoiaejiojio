//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINES 100
#define MAX_NAME_LENGTH 50

typedef struct Medicine {
    char name[MAX_NAME_LENGTH];
    float price;
    int stock;
} Medicine;

Medicine medicines[MAX_MEDICINES];

void addMedicine(char *name, float price, int *position) {
    for (int i = 0; i < MAX_MEDICINES; i++) {
        if (medicines[i].stock == 0) {
            strcpy(medicines[i].name, name);
            medicines[i].price = price;
            medicines[i].stock = 1;
            *position = i;
            break;
        }
    }
}

void displayMedicines() {
    printf("Medicine Name\tPrice\tStock\n");
    for (int i = 0; i < MAX_MEDICINES; i++) {
        if (medicines[i].stock > 0) {
            printf("%s\t\t%.2f\t%d\n", medicines[i].name, medicines[i].price, medicines[i].stock);
        }
    }
}

void sellMedicine(char *name, int quantity, int *position) {
    for (int i = 0; i < MAX_MEDICINES; i++) {
        if (strcasecmp(medicines[i].name, name) == 0 && medicines[i].stock > 0) {
            if (quantity > medicines[i].stock) {
                printf("Insufficient stock for %s.\n", name);
                return;
            }
            medicines[i].stock -= quantity;
            printf("%d unit(s) of %s sold.\n", quantity, name);
            *position = i;
            break;
        }
    }
}

int main() {
    int choice, position;
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;

    for (int i = 0; i < MAX_MEDICINES; i++) {
        medicines[i].stock = 0;
    }

    while (1) {
        printf("\nMedical Store Management System\n");
        printf("1. Add Medicine\n");
        printf("2. Display Medicines\n");
        printf("3. Sell Medicine\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter medicine name: ");
                scanf("%s", name);
                printf("Enter medicine price: ");
                scanf("%f", &price);
                addMedicine(name, price, &position);
                printf("%d unit(s) of %s added.\n", 1, name);
                break;

            case 2:
                displayMedicines();
                break;

            case 3:
                printf("Enter medicine name: ");
                scanf("%s", name);
                printf("Enter quantity to sell: ");
                scanf("%d", &quantity);
                sellMedicine(name, quantity, &position);
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}