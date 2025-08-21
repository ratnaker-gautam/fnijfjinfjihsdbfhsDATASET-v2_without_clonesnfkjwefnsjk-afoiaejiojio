//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the database structure
typedef struct {
    char name[50];
    int age;
    float balance;
} customer_t;

// Define the database functions
void init_db(void);
void add_customer(customer_t *customer);
void view_customers(void);
void update_customer(customer_t *customer);
void delete_customer(customer_t *customer);

// Define the simulation parameters
#define MAX_CUSTOMERS 100
#define CUSTOMER_AGE_RANGE 18 - 65
#define CUSTOMER_BALANCE_RANGE 100 - 1000

// Define the simulation variables
customer_t customers[MAX_CUSTOMERS];
int num_customers = 0;

// Initialize the database
void init_db(void) {
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].name[0] = '\0';
        customers[i].age = 0;
        customers[i].balance = 0;
    }
}

// Add a new customer to the database
void add_customer(customer_t *customer) {
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (strcmp(customers[i].name, "") == 0) {
            break;
        }
    }
    if (i == MAX_CUSTOMERS) {
        printf("Error: Database is full, cannot add new customer.\n");
        return;
    }
    strcpy(customers[i].name, customer->name);
    customers[i].age = customer->age;
    customers[i].balance = customer->balance;
    num_customers++;
}

// View all customers in the database
void view_customers(void) {
    int i;
    for (i = 0; i < num_customers; i++) {
        printf("%d. %s (%d years old, balance: %f)\n", i + 1, customers[i].name, customers[i].age, customers[i].balance);
    }
}

// Update a customer's information in the database
void update_customer(customer_t *customer) {
    int i;
    for (i = 0; i < num_customers; i++) {
        if (strcmp(customers[i].name, customer->name) == 0) {
            customers[i].age = customer->age;
            customers[i].balance = customer->balance;
            break;
        }
    }
    if (i == MAX_CUSTOMERS) {
        printf("Error: Customer not found in the database.\n");
        return;
    }
}

// Delete a customer from the database
void delete_customer(customer_t *customer) {
    int i;
    for (i = 0; i < num_customers; i++) {
        if (strcmp(customers[i].name, customer->name) == 0) {
            memset(&customers[i], 0, sizeof(customer_t));
            num_customers--;
            break;
        }
    }
    if (i == MAX_CUSTOMERS) {
        printf("Error: Customer not found in the database.\n");
        return;
    }
}

int main(void) {
    srand(time(NULL));

    // Initialize the database
    init_db();

    // Add some customers to the database
    customer_t customer1 = {"Alice", 25, 500};
    customer_t customer2 = {"Bob", 35, 750};
    customer_t customer3 = {"Charlie", 45, 1000};
    add_customer(&customer1);
    add_customer(&customer2);
    add_customer(&customer3);

    // View all customers in the database
    view_customers();

    // Update a customer's information
    customer_t updated_customer = {"Charlie", 50, 1200};
    update_customer(&updated_customer);

    // Delete a customer from the database
    delete_customer(&customer2);

    // View all customers in the database again
    view_customers();

    return 0;
}