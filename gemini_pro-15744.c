//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct medicine {
    int id;
    char name[50];
    float price;
    int qty;
};

void add_medicine(struct medicine *m) {
    printf("Enter the medicine ID: ");
    scanf("%d", &m->id);
    printf("Enter the medicine name: ");
    scanf("%s", m->name);
    printf("Enter the medicine price: ");
    scanf("%f", &m->price);
    printf("Enter the medicine quantity: ");
    scanf("%d", &m->qty);
}

void display_medicine(struct medicine *m) {
    printf("Medicine ID: %d\n", m->id);
    printf("Medicine Name: %s\n", m->name);
    printf("Medicine Price: %f\n", m->price);
    printf("Medicine Quantity: %d\n", m->qty);
}

void search_medicine(struct medicine *m, int id) {
    if (m->id == id) {
        display_medicine(m);
    } else {
        printf("Medicine not found!\n");
    }
}

void update_medicine(struct medicine *m) {
    int choice;
    printf("What do you want to update?\n");
    printf("1. Name\n");
    printf("2. Price\n");
    printf("3. Quantity\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    switch (choice) {
        case 1:
            printf("Enter the new medicine name: ");
            scanf("%s", m->name);
            break;
        case 2:
            printf("Enter the new medicine price: ");
            scanf("%f", &m->price);
            break;
        case 3:
            printf("Enter the new medicine quantity: ");
            scanf("%d", &m->qty);
            break;
        default:
            printf("Invalid choice!\n");
    }
}

void delete_medicine(struct medicine *m) {
    m->id = 0;
    strcpy(m->name, "");
    m->price = 0.0;
    m->qty = 0;
}

int main() {
    struct medicine m;
    int choice;
    while (1) {
        printf("1. Add Medicine\n");
        printf("2. Display Medicine\n");
        printf("3. Search Medicine\n");
        printf("4. Update Medicine\n");
        printf("5. Delete Medicine\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_medicine(&m);
                break;
            case 2:
                display_medicine(&m);
                break;
            case 3:
                int id;
                printf("Enter the medicine ID to search: ");
                scanf("%d", &id);
                search_medicine(&m, id);
                break;
            case 4:
                update_medicine(&m);
                break;
            case 5:
                delete_medicine(&m);
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}