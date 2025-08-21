//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definition of a record (structure) for storing customer information
typedef struct {
    char name[50];
    int age;
    char address[100];
} customer_t;

// Definition of a database (array of records)
customer_t customers[100];

// Function to add a new customer to the database
void add_customer(char *name, int age, char *address) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(customers[i].name, name) == 0) {
            printf("Customer already exists in the database\n");
            return;
        }
    }
    strcpy(customers[i].name, name);
    customers[i].age = age;
    strcpy(customers[i].address, address);
    i++;
}

// Function to display all customers in the database
void display_customers() {
    int i;
    for (i = 0; i < 100; i++) {
        printf("%d. %s %d %s\n", i + 1, customers[i].name, customers[i].age, customers[i].address);
    }
}

// Function to search for a customer in the database
int search_customer(char *name) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(customers[i].name, name) == 0) {
            return i + 1;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));

    // Add some customers to the database
    add_customer("John", 25, "123 Main St");
    add_customer("Jane", 30, "456 Elm St");
    add_customer("Bob", 40, "789 Oak St");

    // Display all customers in the database
    display_customers();

    // Search for a customer in the database
    int found = search_customer("John");
    if (found != -1) {
        printf("Found customer %d\n", found);
    } else {
        printf("Customer not found\n");
    }

    return 0;
}