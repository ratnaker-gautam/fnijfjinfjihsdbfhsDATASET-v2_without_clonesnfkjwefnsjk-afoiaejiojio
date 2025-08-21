//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: single-threaded
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct Medicine {
    char name[50];
    float price;
    int quantity;
};

struct MedicalStore {
    struct Medicine medicines[100];
    int num_medicines;
};

void add_medicine(struct MedicalStore *store, struct Medicine medicine) {
    store->medicines[store->num_medicines++] = medicine;
}

void remove_medicine(struct MedicalStore *store, char *name) {
    int i;
    for (i = 0; i < store->num_medicines; i++) {
        if (strcmp(store->medicines[i].name, name) == 0) {
            store->medicines[i] = store->medicines[store->num_medicines - 1];
            store->num_medicines--;
            break;
        }
    }
}

struct Medicine *find_medicine(struct MedicalStore *store, char *name) {
    int i;
    for (i = 0; i < store->num_medicines; i++) {
        if (strcmp(store->medicines[i].name, name) == 0) {
            return &store->medicines[i];
        }
    }
    return NULL;
}

void print_medicine(struct Medicine medicine) {
    printf("Name: %s\n", medicine.name);
    printf("Price: %.2f\n", medicine.price);
    printf("Quantity: %d\n", medicine.quantity);
}

void print_medical_store(struct MedicalStore *store) {
    int i;
    for (i = 0; i < store->num_medicines; i++) {
        print_medicine(store->medicines[i]);
        printf("\n");
    }
}

int main() {
    struct MedicalStore store;
    store.num_medicines = 0;

    // Add some medicines to the store
    struct Medicine medicine1 = {"Paracetamol", 10.0, 100};
    add_medicine(&store, medicine1);
    struct Medicine medicine2 = {"Ibuprofen", 15.0, 50};
    add_medicine(&store, medicine2);
    struct Medicine medicine3 = {"Aspirin", 5.0, 200};
    add_medicine(&store, medicine3);

    // Remove a medicine from the store
    remove_medicine(&store, "Ibuprofen");

    // Find a medicine in the store
    struct Medicine *medicine4 = find_medicine(&store, "Paracetamol");
    if (medicine4 != NULL) {
        printf("Found medicine: ");
        print_medicine(*medicine4);
    } else {
        printf("Medicine not found.\n");
    }

    // Print the medical store
    printf("Medical store:\n");
    print_medical_store(&store);

    return 0;
}