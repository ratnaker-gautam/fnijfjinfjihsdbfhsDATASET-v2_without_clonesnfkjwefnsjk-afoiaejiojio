//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for storing medicine details
typedef struct {
    char name[50];
    int stock;
    float price;
} Medicine;

// Struct for storing store details
typedef struct {
    char name[50];
    int capacity;
    Medicine medicines[10];
    int num_medicines;
} Store;

// Function to add medicine to store
void add_medicine(Store *store, const char *name, int stock, float price) {
    for (int i = 0; i < store->num_medicines; i++) {
        if (strcmp(store->medicines[i].name, name) == 0) {
            printf("Medicine already exists!\n");
            return;
        }
    }

    strcpy(store->medicines[store->num_medicines].name, name);
    store->medicines[store->num_medicines].stock = stock;
    store->medicines[store->num_medicines].price = price;
    store->num_medicines++;
}

// Function to display store inventory
void display_inventory(Store store) {
    printf("\nStore Inventory:\n");
    printf("------------------\n");

    for (int i = 0; i < store.num_medicines; i++) {
        printf("%s: %d stocks @ Rs.%.2f per unit\n", store.medicines[i].name, store.medicines[i].stock, store.medicines[i].price);
    }
}

int main() {
    Store my_store;
    strcpy(my_store.name, "My Medical Store");
    my_store.capacity = 10;

    printf("\n%s\n", my_store.name);

    add_medicine(&my_store, "Paracetamol", 20, 10.50);
    add_medicine(&my_store, "Ibuprofen", 15, 12.00);
    add_medicine(&my_store, "Aspirin", 12, 8.50);
    add_medicine(&my_store, "Paracetamol", 5, 11.00); // Trying to add existing medicine

    display_inventory(my_store);

    return 0;
}