//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct medicine {
    char name[50];
    float price;
};

struct patient {
    char name[50];
    char address[100];
};

struct medical_store {
    char name[50];
    int stock[10];
    int cost[10];
};

void display_menu() {
    printf("\n\t1. Add Medicine\n\t2. Add Patient\n\t3. View Stock\n\t4. View Patients\n\t5. View Cost\n\t6. Exit\n");
}

void add_medicine(struct medical_store *store, struct medicine *medicine) {
    int i = 0;
    printf("\nEnter Medicine Name: ");
    fgets(medicine->name, sizeof(medicine->name), stdin);
    medicine->name[strcspn(medicine->name, "\n")] = '\0';
    printf("\nEnter Medicine Price: ");
    scanf("%f", &medicine->price);
    for (i = 0; i < 10; i++) {
        if (strcmp(medicine->name, store->stock[i]) == 0) {
            printf("\nMedicine '%s' already exists!\n", medicine->name);
            break;
        }
    }
    if (i == 10) {
        store->stock[i] = strdup(medicine->name);
        store->cost[i] = medicine->price;
    }
}

void add_patient(struct medical_store *store, struct patient *patient) {
    printf("\nEnter Patient Name: ");
    fgets(patient->name, sizeof(patient->name), stdin);
    patient->name[strcspn(patient->name, "\n")] = '\0';
    printf("\nEnter Patient Address: ");
    fgets(patient->address, sizeof(patient->address), stdin);
    patient->address[strcspn(patient->address, "\n")] = '\0';
}

void view_stock(struct medical_store *store) {
    printf("\n\tMedical Store Stock:\n\n");
    for (int i = 0; i < 10; i++) {
        printf("\t%s\n", store->stock[i]);
    }
}

void view_patients(struct medical_store *store) {
    printf("\n\tMedical Store Patients:\n\n");
    for (int i = 0; i < 10; i++) {
        printf("\t%s\n", store->stock[i]);
    }
}

void view_cost(struct medical_store *store) {
    printf("\n\tMedical Store Cost:\n\n");
    for (int i = 0; i < 10; i++) {
        printf("\t%s - %.2f\n", store->stock[i], store->cost[i]);
    }
}

int main() {
    struct medical_store store;
    strcpy(store.name, "ABC Medical Store");
    struct medicine medicine;
    struct patient patient;
    int choice;

    while (1) {
        display_menu();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_medicine(&store, &medicine);
                break;
            case 2:
                add_patient(&store, &patient);
                break;
            case 3:
                view_stock(&store);
                break;
            case 4:
                view_patients(&store);
                break;
            case 5:
                view_cost(&store);
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}