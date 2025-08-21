//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINES 100

struct Medicine {
    char name[50];
    float price;
    int quantity;
};

struct MedicalStore {
    struct Medicine medicines[MAX_MEDICINES];
    int num_medicines;
};

void add_medicine(struct MedicalStore *store, struct Medicine medicine) {
    if (store->num_medicines < MAX_MEDICINES) {
        store->medicines[store->num_medicines++] = medicine;
    } else {
        printf("Medicine store is full!\n");
    }
}

void remove_medicine(struct MedicalStore *store, char *name) {
    int i;
    for (i = 0; i < store->num_medicines; i++) {
        if (strcmp(store->medicines[i].name, name) == 0) {
            store->medicines[i] = store->medicines[store->num_medicines - 1];
            store->num_medicines--;
            return;
        }
    }
    printf("Medicine not found!\n");
}

void print_medicine_store(struct MedicalStore *store) {
    int i;
    printf("Medicine Store:\n");
    printf("---------------------\n");
    for (i = 0; i < store->num_medicines; i++) {
        printf("%s  %.2f  %d\n", store->medicines[i].name, store->medicines[i].price, store->medicines[i].quantity);
    }
    printf("---------------------\n");
}

int main() {
    struct MedicalStore store;
    store.num_medicines = 0;

    add_medicine(&store, (struct Medicine){"Paracetamol", 10.0, 50});
    add_medicine(&store, (struct Medicine){"Ibuprofen", 12.0, 40});
    add_medicine(&store, (struct Medicine){"Aspirin", 8.0, 30});

    print_medicine_store(&store);

    remove_medicine(&store, "Ibuprofen");

    print_medicine_store(&store);

    return 0;
}