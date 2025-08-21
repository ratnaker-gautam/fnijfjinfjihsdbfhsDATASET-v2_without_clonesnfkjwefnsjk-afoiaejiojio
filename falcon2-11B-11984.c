//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

struct Customer {
    int id;
    char name[50];
};

typedef struct Customer Customer;

Customer* add_customer(Customer** customers, int* size) {
    int id = *size + 1;
    Customer* new_customer = malloc(sizeof(Customer));
    if (new_customer == NULL) {
        printf("Out of memory\n");
        return NULL;
    }
    strcpy(new_customer->name, "Customer ");
    sprintf(new_customer->name + 7, "%d", id);
    customers[*size] = new_customer;
    *size += 1;
    return new_customer;
}

void check_in(Customer** customers, int* size) {
    int id = 0;
    printf("Enter customer ID: ");
    scanf("%d", &id);
    Customer* customer = NULL;
    for (int i = 0; i < *size; i++) {
        if (customers[i]->id == id) {
            customer = customers[i];
            break;
        }
    }
    if (customer == NULL) {
        printf("Customer not found\n");
        return;
    }
    printf("Customer checked in\n");
}

void check_out(Customer** customers, int* size) {
    int id = 0;
    printf("Enter customer ID: ");
    scanf("%d", &id);
    Customer* customer = NULL;
    for (int i = 0; i < *size; i++) {
        if (customers[i]->id == id) {
            customer = customers[i];
            break;
        }
    }
    if (customer == NULL) {
        printf("Customer not found\n");
        return;
    }
    printf("Customer checked out\n");
    free(customer);
    *size -= 1;
}

int main() {
    Customer* customers[100];
    int size = 0;
    for (int i = 0; i < 100; i++) {
        customers[i] = NULL;
    }
    while (1) {
        printf("1. Add customer\n");
        printf("2. Check in customer\n");
        printf("3. Check out customer\n");
        printf("4. Exit\n");
        int choice = 0;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                Customer* new_customer = add_customer(customers, &size);
                if (new_customer!= NULL) {
                    printf("Customer added successfully\n");
                }
                break;
            case 2:
                check_in(customers, &size);
                break;
            case 3:
                check_out(customers, &size);
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice\n");
                break;
        }
    }
    return 0;
}