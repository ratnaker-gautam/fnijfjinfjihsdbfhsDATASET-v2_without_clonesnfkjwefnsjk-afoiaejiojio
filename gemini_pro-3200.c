//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

struct medicine {
    char name[50];
    float price;
    int quantity;
};

void addMedicine(struct medicine *med) {
    printf("Enter medicine name: ");
    scanf("%s", med->name);
    printf("Enter medicine price: ");
    scanf("%f", &med->price);
    printf("Enter medicine quantity: ");
    scanf("%d", &med->quantity);
}

void displayMedicine(struct medicine *med) {
    printf("Medicine name: %s\n", med->name);
    printf("Medicine price: %.2f\n", med->price);
    printf("Medicine quantity: %d\n", med->quantity);
}

void searchMedicine(struct medicine *med, char *name) {
    if (strcmp(med->name, name) == 0) {
        displayMedicine(med);
    } else {
        printf("Medicine not found.\n");
    }
}

void updateMedicine(struct medicine *med) {
    int choice;
    do {
        printf("1. Update name\n");
        printf("2. Update price\n");
        printf("3. Update quantity\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter new medicine name: ");
                scanf("%s", med->name);
                break;
            case 2:
                printf("Enter new medicine price: ");
                scanf("%f", &med->price);
                break;
            case 3:
                printf("Enter new medicine quantity: ");
                scanf("%d", &med->quantity);
                break;
            case 4:
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);
}

void deleteMedicine(struct medicine *med) {
    med->name[0] = '\0';
    med->price = 0.0;
    med->quantity = 0;
}

void main() {
    struct medicine med;
    int choice;
    do {
        printf("1. Add medicine\n");
        printf("2. Display medicine\n");
        printf("3. Search medicine\n");
        printf("4. Update medicine\n");
        printf("5. Delete medicine\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addMedicine(&med);
                break;
            case 2:
                displayMedicine(&med);
                break;
            case 3:
                char name[50];
                printf("Enter medicine name to search: ");
                scanf("%s", name);
                searchMedicine(&med, name);
                break;
            case 4:
                updateMedicine(&med);
                break;
            case 5:
                deleteMedicine(&med);
                break;
            case 6:
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 6);
}