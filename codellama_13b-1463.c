//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: medieval
/*
 * A medieval-style medical store management system in C
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the structure for a patient
typedef struct {
    char name[30];
    int age;
    char gender;
    char condition[30];
} Patient;

// Define the structure for a medication
typedef struct {
    char name[30];
    int price;
    char expiration_date[10];
} Medication;

// Define the structure for a medical store
typedef struct {
    Medication medications[100];
    int num_medications;
    Patient patients[100];
    int num_patients;
} MedicalStore;

// Function to add a patient to the store
void add_patient(MedicalStore *store, Patient patient) {
    store->patients[store->num_patients] = patient;
    store->num_patients++;
}

// Function to add a medication to the store
void add_medication(MedicalStore *store, Medication medication) {
    store->medications[store->num_medications] = medication;
    store->num_medications++;
}

// Function to search for a medication by name
Medication *search_medication(MedicalStore *store, char *name) {
    for (int i = 0; i < store->num_medications; i++) {
        if (strcmp(store->medications[i].name, name) == 0) {
            return &store->medications[i];
        }
    }
    return NULL;
}

// Function to display all patients in the store
void display_patients(MedicalStore *store) {
    for (int i = 0; i < store->num_patients; i++) {
        printf("Patient %d: %s (%d years old, %c)\n", i + 1, store->patients[i].name, store->patients[i].age, store->patients[i].gender);
    }
}

// Function to display all medications in the store
void display_medications(MedicalStore *store) {
    for (int i = 0; i < store->num_medications; i++) {
        printf("Medication %d: %s (%d, %s)\n", i + 1, store->medications[i].name, store->medications[i].price, store->medications[i].expiration_date);
    }
}

// Function to search for a patient by name
Patient *search_patient(MedicalStore *store, char *name) {
    for (int i = 0; i < store->num_patients; i++) {
        if (strcmp(store->patients[i].name, name) == 0) {
            return &store->patients[i];
        }
    }
    return NULL;
}

// Main function
int main() {
    MedicalStore store;
    store.num_medications = 0;
    store.num_patients = 0;

    // Add some medications to the store
    add_medication(&store, (Medication){"Paracetamol", 10, "2023-02-28"});
    add_medication(&store, (Medication){"Ibuprofen", 15, "2023-03-31"});
    add_medication(&store, (Medication){"Aspirin", 20, "2023-04-30"});

    // Add some patients to the store
    add_patient(&store, (Patient){"John Doe", 35, 'M', "headache"});
    add_patient(&store, (Patient){"Jane Doe", 25, 'F', "fever"});
    add_patient(&store, (Patient){"Bob Smith", 40, 'M', "cold"});

    // Display all patients in the store
    display_patients(&store);

    // Display all medications in the store
    display_medications(&store);

    // Search for a medication by name
    Medication *medication = search_medication(&store, "Paracetamol");
    if (medication != NULL) {
        printf("Found medication: %s (%d, %s)\n", medication->name, medication->price, medication->expiration_date);
    } else {
        printf("Medication not found\n");
    }

    // Search for a patient by name
    Patient *patient = search_patient(&store, "Jane Doe");
    if (patient != NULL) {
        printf("Found patient: %s (%d years old, %c)\n", patient->name, patient->age, patient->gender);
    } else {
        printf("Patient not found\n");
    }

    return 0;
}