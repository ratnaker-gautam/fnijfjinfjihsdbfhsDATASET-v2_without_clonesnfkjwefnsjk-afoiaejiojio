//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structs for patients and drugs
typedef struct {
    char name[50];
    char age[3];
    char gender[7];
    char diagnosis[50];
    char medication[50];
} Patient;

typedef struct {
    char name[50];
    char price[10];
    char dosage[10];
    char duration[10];
} Drug;

// Function prototypes
void printPatient(Patient);
void printDrug(Drug);
void addPatient(Patient);
void addDrug(Drug);
void removePatient(int);
void removeDrug(int);

// Global variables
Patient patients[100];
Drug drugs[100];
int numPatients = 0;
int numDrugs = 0;

// Function to print a patient
void printPatient(Patient patient) {
    printf("Name: %s\n", patient.name);
    printf("Age: %s\n", patient.age);
    printf("Gender: %s\n", patient.gender);
    printf("Diagnosis: %s\n", patient.diagnosis);
    printf("Medication: %s\n", patient.medication);
}

// Function to print a drug
void printDrug(Drug drug) {
    printf("Name: %s\n", drug.name);
    printf("Price: %s\n", drug.price);
    printf("Dosage: %s\n", drug.dosage);
    printf("Duration: %s\n", drug.duration);
}

// Function to add a patient
void addPatient(Patient patient) {
    patients[numPatients] = patient;
    numPatients++;
}

// Function to add a drug
void addDrug(Drug drug) {
    drugs[numDrugs] = drug;
    numDrugs++;
}

// Function to remove a patient
void removePatient(int index) {
    for (int i = index; i < numPatients - 1; i++) {
        patients[i] = patients[i + 1];
    }
    numPatients--;
}

// Function to remove a drug
void removeDrug(int index) {
    for (int i = index; i < numDrugs - 1; i++) {
        drugs[i] = drugs[i + 1];
    }
    numDrugs--;
}

int main() {
    // Add patients and drugs
    Patient patient1 = {"John Doe", "45", "Male", "Diabetes", "Insulin"};
    addPatient(patient1);

    Drug drug1 = {"Insulin", "100", "100mg", "1 month"};
    addDrug(drug1);

    // Print patients and drugs
    for (int i = 0; i < numPatients; i++) {
        printPatient(patients[i]);
    }
    for (int i = 0; i < numDrugs; i++) {
        printDrug(drugs[i]);
    }

    // Remove a patient and a drug
    removePatient(0);
    removeDrug(0);

    // Print patients and drugs again
    for (int i = 0; i < numPatients; i++) {
        printPatient(patients[i]);
    }
    for (int i = 0; i < numDrugs; i++) {
        printDrug(drugs[i]);
    }

    return 0;
}