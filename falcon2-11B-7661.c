//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure for a patient record
typedef struct {
    char name[50];
    char address[100];
    char phone[15];
} Patient;

// Structure for the medical store
typedef struct {
    int numPatients;
    Patient patients[100];
} MedicalStore;

int main() {
    MedicalStore medicalStore;
    
    // Initialize the medical store
    medicalStore.numPatients = 0;
    
    // Menu loop
    while (1) {
        // Print menu
        printf("Medical Store Management System\n");
        printf("1. Add Patient\n");
        printf("2. Update Patient\n");
        printf("3. Delete Patient\n");
        printf("4. Search Patient\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        
        // Get user input
        int choice;
        scanf("%d", &choice);
        
        // Handle user input
        switch (choice) {
            case 1:
                addPatient(&medicalStore);
                break;
            case 2:
                updatePatient(&medicalStore);
                break;
            case 3:
                deletePatient(&medicalStore);
                break;
            case 4:
                searchPatient(&medicalStore);
                break;
            case 5:
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    
    return 0;
}

// Function to add a patient to the medical store
void addPatient(MedicalStore *medicalStore) {
    int i;
    printf("Enter patient name: ");
    scanf("%s", medicalStore->patients[medicalStore->numPatients].name);
    
    printf("Enter patient address: ");
    scanf("%s", medicalStore->patients[medicalStore->numPatients].address);
    
    printf("Enter patient phone number: ");
    scanf("%s", medicalStore->patients[medicalStore->numPatients].phone);
    
    // Increment the number of patients
    medicalStore->numPatients++;
}

// Function to update a patient in the medical store
void updatePatient(MedicalStore *medicalStore) {
    int i;
    printf("Enter patient index (1-%d): ", medicalStore->numPatients);
    scanf("%d", &i);
    
    if (i < 0 || i > medicalStore->numPatients) {
        printf("Invalid index. Please try again.\n");
        return;
    }
    
    printf("Enter patient name: ");
    scanf("%s", medicalStore->patients[i].name);
    
    printf("Enter patient address: ");
    scanf("%s", medicalStore->patients[i].address);
    
    printf("Enter patient phone number: ");
    scanf("%s", medicalStore->patients[i].phone);
}

// Function to delete a patient from the medical store
void deletePatient(MedicalStore *medicalStore) {
    int i;
    printf("Enter patient index (1-%d): ", medicalStore->numPatients);
    scanf("%d", &i);
    
    if (i < 0 || i > medicalStore->numPatients) {
        printf("Invalid index. Please try again.\n");
        return;
    }
    
    memset(&medicalStore->patients[i], 0, sizeof(medicalStore->patients[i]));
    
    // Decrement the number of patients
    medicalStore->numPatients--;
}

// Function to search for a patient in the medical store
void searchPatient(MedicalStore *medicalStore) {
    int i;
    char searchString[100];
    printf("Enter patient name or phone number: ");
    scanf("%s", searchString);
    
    for (i = 0; i < medicalStore->numPatients; i++) {
        if (strcmp(medicalStore->patients[i].name, searchString) == 0 || strcmp(medicalStore->patients[i].phone, searchString) == 0) {
            printf("Patient found.\n");
            printf("Name: %s\n", medicalStore->patients[i].name);
            printf("Address: %s\n", medicalStore->patients[i].address);
            printf("Phone: %s\n", medicalStore->patients[i].phone);
            return;
        }
    }
    
    printf("Patient not found.\n");
}