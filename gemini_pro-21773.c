//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct medicine {
    char name[50];
    float price;
    int quantity;
};

struct customer {
    char name[50];
    char address[100];
    char phone[20];
};

struct bill {
    char customerName[50];
    char customerAddress[100];
    char customerPhone[20];
    struct medicine medicines[100];
    int numMedicines;
    float totalAmount;
};

void addMedicine(struct medicine *medicines, int *numMedicines) {
    printf("Enter medicine name: ");
    scanf("%s", medicines[*numMedicines].name);
    printf("Enter medicine price: ");
    scanf("%f", &medicines[*numMedicines].price);
    printf("Enter medicine quantity: ");
    scanf("%d", &medicines[*numMedicines].quantity);
    (*numMedicines)++;
}

void addCustomer(struct customer *customers, int *numCustomers) {
    printf("Enter customer name: ");
    scanf("%s", customers[*numCustomers].name);
    printf("Enter customer address: ");
    scanf("%s", customers[*numCustomers].address);
    printf("Enter customer phone: ");
    scanf("%s", customers[*numCustomers].phone);
    (*numCustomers)++;
}

void generateBill(struct bill *bills, int *numBills, struct medicine *medicines, int numMedicines, struct customer *customers, int numCustomers) {
    int customerIndex;
    printf("Enter customer index: ");
    scanf("%d", &customerIndex);
    strcpy(bills[*numBills].customerName, customers[customerIndex].name);
    strcpy(bills[*numBills].customerAddress, customers[customerIndex].address);
    strcpy(bills[*numBills].customerPhone, customers[customerIndex].phone);
    int numMedicinesInBill;
    printf("Enter number of medicines in bill: ");
    scanf("%d", &numMedicinesInBill);
    bills[*numBills].numMedicines = numMedicinesInBill;
    for (int i = 0; i < numMedicinesInBill; i++) {
        int medicineIndex;
        printf("Enter medicine index: ");
        scanf("%d", &medicineIndex);
        bills[*numBills].medicines[i] = medicines[medicineIndex];
    }
    float totalAmount = 0;
    for (int i = 0; i < numMedicinesInBill; i++) {
        totalAmount += bills[*numBills].medicines[i].price * bills[*numBills].medicines[i].quantity;
    }
    bills[*numBills].totalAmount = totalAmount;
    (*numBills)++;
}

void printMedicine(struct medicine *medicine) {
    printf("Name: %s\n", medicine->name);
    printf("Price: %.2f\n", medicine->price);
    printf("Quantity: %d\n", medicine->quantity);
}

void printCustomer(struct customer *customer) {
    printf("Name: %s\n", customer->name);
    printf("Address: %s\n", customer->address);
    printf("Phone: %s\n", customer->phone);
}

void printBill(struct bill *bill) {
    printf("Customer Name: %s\n", bill->customerName);
    printf("Customer Address: %s\n", bill->customerAddress);
    printf("Customer Phone: %s\n", bill->customerPhone);
    printf("Medicines:\n");
    for (int i = 0; i < bill->numMedicines; i++) {
        printMedicine(&bill->medicines[i]);
    }
    printf("Total Amount: %.2f\n", bill->totalAmount);
}

int main() {
    struct medicine medicines[100];
    int numMedicines = 0;
    struct customer customers[100];
    int numCustomers = 0;
    struct bill bills[100];
    int numBills = 0;
    int choice;
    while (1) {
        printf("1. Add Medicine\n");
        printf("2. Add Customer\n");
        printf("3. Generate Bill\n");
        printf("4. Print Medicine\n");
        printf("5. Print Customer\n");
        printf("6. Print Bill\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addMedicine(medicines, &numMedicines);
                break;
            case 2:
                addCustomer(customers, &numCustomers);
                break;
            case 3:
                generateBill(bills, &numBills, medicines, numMedicines, customers, numCustomers);
                break;
            case 4:
                int medicineIndex;
                printf("Enter medicine index: ");
                scanf("%d", &medicineIndex);
                printMedicine(&medicines[medicineIndex]);
                break;
            case 5:
                int customerIndex;
                printf("Enter customer index: ");
                scanf("%d", &customerIndex);
                printCustomer(&customers[customerIndex]);
                break;
            case 6:
                int billIndex;
                printf("Enter bill index: ");
                scanf("%d", &billIndex);
                printBill(&bills[billIndex]);
                break;
            case 7:
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}