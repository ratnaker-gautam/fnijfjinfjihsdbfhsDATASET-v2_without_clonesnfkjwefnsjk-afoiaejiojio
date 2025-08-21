//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Customer {
    char name[50];
    char address[100];
    int phone[15];
};

struct Product {
    char name[50];
    int price;
};

struct MedicalStore {
    int id;
    char name[50];
    struct Customer customers[100];
    struct Product products[100];
};

int main() {
    struct MedicalStore store;
    store.id = 1;
    strcpy(store.name, "Medical Store");

    struct Customer customer1;
    strcpy(customer1.name, "John Doe");
    strcpy(customer1.address, "123 Main St.");
    for (int i = 0; i < 15; i++) {
        customer1.phone[i] = '0' + (i % 10);
    }
    store.customers[0] = customer1;

    struct Product product1;
    strcpy(product1.name, "Pain Reliever");
    product1.price = 10.99;
    store.products[0] = product1;

    printf("Medical Store ID: %d\n", store.id);
    printf("Medical Store Name: %s\n", store.name);
    printf("Customers:\n");
    for (int i = 0; i < 100; i++) {
        printf("%s - %s - %s\n", store.customers[i].name, store.customers[i].address, store.customers[i].phone);
    }
    printf("Products:\n");
    for (int i = 0; i < 100; i++) {
        printf("%s - $%.2f\n", store.products[i].name, store.products[i].price);
    }
    return 0;
}