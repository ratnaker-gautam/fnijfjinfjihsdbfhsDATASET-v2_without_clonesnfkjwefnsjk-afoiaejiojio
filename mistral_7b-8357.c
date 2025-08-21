//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINE_NAME_LENGTH 50
#define MAX_SUPPLIER_NAME_LENGTH 50
#define MAX_STOCK_QUANTITY 100

typedef struct Medicine {
    char name[MAX_MEDICINE_NAME_LENGTH];
    int stock_quantity;
} Medicine;

typedef struct Supplier {
    char name[MAX_SUPPLIER_NAME_LENGTH];
    Medicine medicines[MAX_STOCK_QUANTITY];
} Supplier;

void addMedicineToSupplier(Supplier *supplier, char *medicineName, int quantity) {
    for (int i = 0; i < MAX_STOCK_QUANTITY; i++) {
        if (supplier->medicines[i].stock_quantity == 0) {
            strcpy(supplier->medicines[i].name, medicineName);
            supplier->medicines[i].stock_quantity = quantity;
            break;
        }
    }
}

void printSupplierInventory(Supplier supplier) {
    printf("Supplier: %s\n", supplier.name);
    printf("----------------------\n");
    for (int i = 0; i < MAX_STOCK_QUANTITY; i++) {
        if (supplier.medicines[i].stock_quantity > 0) {
            printf("%s: %d\n", supplier.medicines[i].name, supplier.medicines[i].stock_quantity);
        }
    }
}

int main() {
    Supplier supplier;
    strcpy(supplier.name, "ABC Pharma");

    addMedicineToSupplier(&supplier, "Paracetamol", 50);
    addMedicineToSupplier(&supplier, "Ibuprofen", 25);
    addMedicineToSupplier(&supplier, "Aspirin", 10);

    printSupplierInventory(supplier);

    return 0;
}