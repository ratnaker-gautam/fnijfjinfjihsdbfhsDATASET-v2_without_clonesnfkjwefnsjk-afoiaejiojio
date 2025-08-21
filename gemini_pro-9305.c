//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct medicine {
    char name[50];
    char type[50];
    int quantity;
    float price;
};

struct customer {
    char name[50];
    char address[100];
    char phone[20];
};

void addMedicine(struct medicine *m) {
    printf("Enter the name of the medicine: ");
    scanf("%s", m->name);
    printf("Enter the type of the medicine: ");
    scanf("%s", m->type);
    printf("Enter the quantity of the medicine: ");
    scanf("%d", &m->quantity);
    printf("Enter the price of the medicine: ");
    scanf("%f", &m->price);
}

void addCustomer(struct customer *c) {
    printf("Enter the name of the customer: ");
    scanf("%s", c->name);
    printf("Enter the address of the customer: ");
    scanf("%s", c->address);
    printf("Enter the phone number of the customer: ");
    scanf("%s", c->phone);
}

void displayMedicine(struct medicine m) {
    printf("Name: %s\n", m.name);
    printf("Type: %s\n", m.type);
    printf("Quantity: %d\n", m.quantity);
    printf("Price: %f\n", m.price);
}

void displayCustomer(struct customer c) {
    printf("Name: %s\n", c.name);
    printf("Address: %s\n", c.address);
    printf("Phone: %s\n", c.phone);
}

void sellMedicine(struct medicine *m, int quantity) {
    if (m->quantity >= quantity) {
        m->quantity -= quantity;
        printf("Medicine sold successfully!\n");
    } else {
        printf("Insufficient quantity!\n");
    }
}

int main() {
    int choice;
    struct medicine medicines[100];
    struct customer customers[100];
    int numMedicines = 0;
    int numCustomers = 0;

    while (1) {
        printf("1. Add medicine\n");
        printf("2. Add customer\n");
        printf("3. Display medicine\n");
        printf("4. Display customer\n");
        printf("5. Sell medicine\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMedicine(&medicines[numMedicines]);
                numMedicines++;
                break;
            case 2:
                addCustomer(&customers[numCustomers]);
                numCustomers++;
                break;
            case 3:
                for (int i = 0; i < numMedicines; i++) {
                    displayMedicine(medicines[i]);
                    printf("\n");
                }
                break;
            case 4:
                for (int i = 0; i < numCustomers; i++) {
                    displayCustomer(customers[i]);
                    printf("\n");
                }
                break;
            case 5:
                char medicineName[50];
                int quantity;
                printf("Enter the name of the medicine: ");
                scanf("%s", medicineName);
                printf("Enter the quantity: ");
                scanf("%d", &quantity);
                for (int i = 0; i < numMedicines; i++) {
                    if (strcmp(medicines[i].name, medicineName) == 0) {
                        sellMedicine(&medicines[i], quantity);
                        break;
                    }
                }
                break;
            case 6:
                exit(0);
                break;
            default:
                printf("Invalid choice!\n");
                break;
        }
    }

    return 0;
}