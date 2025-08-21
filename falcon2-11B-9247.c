//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct patient {
    char name[100];
    int age;
    char address[100];
};

struct medicine {
    char name[100];
    int quantity;
};

struct store {
    struct medicine medicines[10];
    struct patient patients[10];
    int medicine_index;
    int patient_index;
};

void store_init(struct store* store) {
    store->medicine_index = 0;
    store->patient_index = 0;
}

void store_add_medicine(struct store* store, struct medicine medicine) {
    if (store->medicine_index == 10) {
        printf("Maximum number of medicines reached.\n");
        return;
    }
    strcpy(store->medicines[store->medicine_index].name, medicine.name);
    store->medicines[store->medicine_index].quantity = medicine.quantity;
    store->medicine_index++;
}

void store_add_patient(struct store* store, struct patient patient) {
    if (store->patient_index == 10) {
        printf("Maximum number of patients reached.\n");
        return;
    }
    strcpy(store->patients[store->patient_index].name, patient.name);
    store->patients[store->patient_index].age = patient.age;
    strcpy(store->patients[store->patient_index].address, patient.address);
    store->patient_index++;
}

void store_print_medicines(struct store* store) {
    if (store->medicine_index == 0) {
        printf("No medicines in the store.\n");
        return;
    }
    for (int i = 0; i < store->medicine_index; i++) {
        printf("Medicine name: %s\n", store->medicines[i].name);
        printf("Quantity: %d\n", store->medicines[i].quantity);
    }
}

void store_print_patients(struct store* store) {
    if (store->patient_index == 0) {
        printf("No patients in the store.\n");
        return;
    }
    for (int i = 0; i < store->patient_index; i++) {
        printf("Patient name: %s\n", store->patients[i].name);
        printf("Age: %d\n", store->patients[i].age);
        printf("Address: %s\n", store->patients[i].address);
    }
}

int main() {
    struct store store;
    store_init(&store);

    struct medicine medicine1 = {"Paracetamol", 10};
    struct medicine medicine2 = {"Ibuprofen", 5};
    store_add_medicine(&store, medicine1);
    store_add_medicine(&store, medicine2);

    struct patient patient1 = {"John Doe", 30, "123 Main St."};
    struct patient patient2 = {"Jane Smith", 25, "456 Elm St."};
    store_add_patient(&store, patient1);
    store_add_patient(&store, patient2);

    store_print_medicines(&store);
    store_print_patients(&store);

    return 0;
}