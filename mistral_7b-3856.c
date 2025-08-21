//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    char name[50];
    int stock;
    float price;
} Medicine;

typedef struct {
    int id;
    char name[50];
    Medicine medicines[10];
    int num_medicines;
} Store;

void print_store(Store *store) {
    printf("***** Happy Medical Store *****\n");
    printf("ID: %d\n", store->id);
    printf("Name: %s\n", store->name);
    printf("Medicines:\n");
    for (int i = 0; i < store->num_medicines; i++) {
        printf("%s: Stock %d, Price %.2f\n", store->medicines[i].name, store->medicines[i].stock, store->medicines[i].price);
    }
}

void add_medicine(Store *store, Medicine medicine) {
    store->medicines[store->num_medicines++] = medicine;
}

void restock(Store *store, char *medicine_name, int quantity) {
    for (int i = 0; i < store->num_medicines; i++) {
        if (strcmp(store->medicines[i].name, medicine_name) == 0) {
            store->medicines[i].stock += quantity;
            printf("Successfully restocked %d units of %s.\n", quantity, medicine_name);
            return;
        }
    }
    printf("Medicine %s not found.\n", medicine_name);
}

int main() {
    Store my_store = {1, "Happy's Medical Store", {}};

    Medicine paracetamol = {"Paracetamol", 50, 5.0};
    Medicine ibuprofen = {"Ibuprofen", 30, 7.5};
    Medicine aspirin = {"Aspirin", 20, 3.5};

    add_medicine(&my_store, paracetamol);
    add_medicine(&my_store, ibuprofen);
    add_medicine(&my_store, aspirin);

    print_store(&my_store);

    restock(&my_store, "Paracetamol", 10);
    restock(&my_store, "Ibuprofen", 5);

    print_store(&my_store);

    return 0;
}