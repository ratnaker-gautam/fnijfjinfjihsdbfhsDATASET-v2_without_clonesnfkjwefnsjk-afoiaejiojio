//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINES 100
#define MAX_CUSTOMERS 50

typedef struct {
    char name[50];
    char type[50];
    int quantity;
    float price;
} Medicine;

typedef struct {
    char name[50];
    char address[100];
    int phone;
} Customer;

FILE *fp;

void init() {
    fp = fopen("data.txt", "wb");
    if (fp == NULL) {
        printf("Error creating file\n");
        exit(0);
    }
}

void addMedicine(Medicine medicine) {
    fseek(fp, 0, SEEK_END);
    fwrite(&medicine, sizeof(Medicine), 1, fp);
}

void addCustomer(Customer customer) {
    fseek(fp, 0, SEEK_END);
    fwrite(&customer, sizeof(Customer), 1, fp);
}

void displayMedicines() {
    fseek(fp, 0, SEEK_SET);
    Medicine medicine;
    while (fread(&medicine, sizeof(Medicine), 1, fp) == 1) {
        printf("%s %s %d %.2f\n", medicine.name, medicine.type, medicine.quantity, medicine.price);
    }
}

void displayCustomers() {
    fseek(fp, 0, SEEK_SET);
    Customer customer;
    while (fread(&customer, sizeof(Customer), 1, fp) == 1) {
        printf("%s %s %d\n", customer.name, customer.address, customer.phone);
    }
}

int main() {
    init();
    addMedicine((Medicine) {"Paracetamol", "Tablet", 100, 10.00});
    addMedicine((Medicine) {"Ibuprofen", "Tablet", 50, 8.00});
    addCustomer((Customer) {"John Doe", "123 Main St", 1234567890});
    addCustomer((Customer) {"Jane Smith", "456 Elm St", 9876543210});
    displayMedicines();
    displayCustomers();
    fclose(fp);
    return 0;
}