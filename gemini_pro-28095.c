//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct medicine {
    char *name;
    int quantity;
    float price;
};

struct medical_store {
    char *name;
    char *address;
    struct medicine *medicines;
    int num_medicines;
};

struct medical_store *create_medical_store(char *name, char *address) {
    struct medical_store *store = (struct medical_store *)malloc(sizeof(struct medical_store));
    store->name = name;
    store->address = address;
    store->medicines = NULL;
    store->num_medicines = 0;
    return store;
}

void add_medicine(struct medical_store *store, char *name, int quantity, float price) {
    store->medicines = (struct medicine *)realloc(store->medicines, sizeof(struct medicine) * (store->num_medicines + 1));
    store->medicines[store->num_medicines].name = name;
    store->medicines[store->num_medicines].quantity = quantity;
    store->medicines[store->num_medicines].price = price;
    store->num_medicines++;
}

void print_medical_store(struct medical_store *store) {
    printf("Name: %s\n", store->name);
    printf("Address: %s\n", store->address);
    printf("Number of Medicines: %d\n", store->num_medicines);
    for (int i = 0; i < store->num_medicines; i++) {
        printf("Name: %s, Quantity: %d, Price: %.2f\n", store->medicines[i].name, store->medicines[i].quantity, store->medicines[i].price);
    }
}

int main() {
    struct medical_store *store = create_medical_store("ABC Medical Store", "123 Main Street");
    add_medicine(store, "Paracetamol", 100, 10.0);
    add_medicine(store, "Ibuprofen", 50, 15.0);
    add_medicine(store, "Aspirin", 25, 5.0);
    print_medical_store(store);
    return 0;
}