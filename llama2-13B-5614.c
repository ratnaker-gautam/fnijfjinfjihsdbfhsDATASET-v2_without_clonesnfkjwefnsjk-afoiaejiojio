//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to represent a customer
struct customer {
    char name[50];
    char address[100];
    int age;
    double balance;
};

// Function to create a new customer
struct customer *new_customer(char *name, char *address, int age, double balance) {
    struct customer *cust;
    cust = (struct customer *)malloc(sizeof(struct customer));
    strcpy(cust->name, name);
    strcpy(cust->address, address);
    cust->age = age;
    cust->balance = balance;
    return cust;
}

// Function to retrieve a customer's information
struct customer *get_customer(int cust_id) {
    struct customer *cust;
    // Simulate database search
    srand(time(NULL));
    if (cust_id == 1) {
        cust = (struct customer *)malloc(sizeof(struct customer));
        strcpy(cust->name, "John Doe");
        strcpy(cust->address, "123 Main St");
        cust->age = 35;
        cust->balance = 1000.00;
    } else if (cust_id == 2) {
        cust = (struct customer *)malloc(sizeof(struct customer));
        strcpy(cust->name, "Jane Doe");
        strcpy(cust->address, "456 Elm St");
        cust->age = 27;
        cust->balance = 500.00;
    } else {
        // Simulate not found error
        printf("Customer not found\n");
        return NULL;
    }
    return cust;
}

// Function to update a customer's information
void update_customer(int cust_id, char *name, char *address, int age, double balance) {
    struct customer *cust;
    cust = get_customer(cust_id);
    if (cust != NULL) {
        strcpy(cust->name, name);
        strcpy(cust->address, address);
        cust->age = age;
        cust->balance = balance;
    } else {
        // Simulate not found error
        printf("Customer not found\n");
    }
}

// Function to delete a customer
void delete_customer(int cust_id) {
    struct customer *cust;
    cust = get_customer(cust_id);
    if (cust != NULL) {
        free(cust);
    } else {
        // Simulate not found error
        printf("Customer not found\n");
    }
}

int main() {
    struct customer *cust1, *cust2;
    cust1 = new_customer("John Doe", "123 Main St", 35, 1000.00);
    cust2 = new_customer("Jane Doe", "456 Elm St", 27, 500.00);

    // Update and delete customers
    update_customer(1, "Jane Doe", "567 Oak St", 28, 600.00);
    delete_customer(2);

    // Retrieve and print customers
    printf("Customer 1: \n");
    print_customer(cust1);
    printf("Customer 2: \n");
    print_customer(cust2);

    return 0;
}

// Function to print a customer's information
void print_customer(struct customer *cust) {
    printf("Name: %s\n", cust->name);
    printf("Address: %s\n", cust->address);
    printf("Age: %d\n", cust->age);
    printf("Balance: %f\n", cust->balance);
}