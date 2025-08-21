//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NO_OF_CUSTOMERS 1000
#define MAX_NO_OF_ITEMS 100

// Structure to store customer information
typedef struct customer {
    char name[50];
    int age;
    int gender;
    int item_purchased[MAX_NO_OF_ITEMS];
} customer_t;

// Function to initialize customer data
void init_customer_data(customer_t* customers, int no_of_customers) {
    int i, j;
    for (i = 0; i < no_of_customers; i++) {
        // Generate random names and ages
        sprintf(customers[i].name, "Customer %d", i + 1);
        customers[i].age = (int)(rand() % 100) + 1;
        
        // Generate random gender
        if (rand() % 2 == 0) {
            customers[i].gender = 1; // Male
        } else {
            customers[i].gender = 0; // Female
        }
        
        // Generate random items purchased
        for (j = 0; j < MAX_NO_OF_ITEMS; j++) {
            customers[i].item_purchased[j] = (int)(rand() % 10) + 1;
        }
    }
}

// Function to print customer data
void print_customer_data(customer_t* customers, int no_of_customers) {
    int i;
    for (i = 0; i < no_of_customers; i++) {
        printf("Customer %d:\n", i + 1);
        printf("Name: %s\n", customers[i].name);
        printf("Age: %d\n", customers[i].age);
        printf("Gender: %d\n", customers[i].gender);
        printf("Items Purchased:\n");
        int j;
        for (j = 0; j < MAX_NO_OF_ITEMS; j++) {
            printf("%d ", customers[i].item_purchased[j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize customer data
    customer_t customers[MAX_NO_OF_CUSTOMERS];
    int no_of_customers = 50;
    init_customer_data(customers, no_of_customers);

    // Print customer data
    print_customer_data(customers, no_of_customers);

    return 0;
}