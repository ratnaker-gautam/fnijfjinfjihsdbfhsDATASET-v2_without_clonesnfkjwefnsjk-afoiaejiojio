//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
} customer;

typedef struct {
    char name[50];
    char manufacturer[50];
    char dosage[20];
    char price[20];
    int quantity;
} medicine;

typedef struct {
    int customer_id;
    int medicine_id;
    int quantity;
    char date[20];
} order;

// Function to add a new customer
void add_customer(customer *customers, int *num_customers) {
    // Get the customer's details
    printf("Enter the customer's name: ");
    scanf(" %[^\n]%*c", customers[*num_customers].name);
    printf("Enter the customer's address: ");
    scanf(" %[^\n]%*c", customers[*num_customers].address);
    printf("Enter the customer's phone number: ");
    scanf(" %[^\n]%*c", customers[*num_customers].phone);
    printf("Enter the customer's email address: ");
    scanf(" %[^\n]%*c", customers[*num_customers].email);

    // Increment the number of customers
    (*num_customers)++;
}

// Function to add a new medicine
void add_medicine(medicine *medicines, int *num_medicines) {
    // Get the medicine's details
    printf("Enter the medicine's name: ");
    scanf(" %[^\n]%*c", medicines[*num_medicines].name);
    printf("Enter the medicine's manufacturer: ");
    scanf(" %[^\n]%*c", medicines[*num_medicines].manufacturer);
    printf("Enter the medicine's dosage: ");
    scanf(" %[^\n]%*c", medicines[*num_medicines].dosage);
    printf("Enter the medicine's price: ");
    scanf(" %[^\n]%*c", medicines[*num_medicines].price);
    printf("Enter the medicine's quantity: ");
    scanf("%d", &medicines[*num_medicines].quantity);

    // Increment the number of medicines
    (*num_medicines)++;
}

// Function to add a new order
void add_order(order *orders, int *num_orders, customer *customers, int num_customers, medicine *medicines, int num_medicines) {
    // Get the order's details
    printf("Enter the customer's ID: ");
    int customer_id;
    scanf("%d", &customer_id);

    printf("Enter the medicine's ID: ");
    int medicine_id;
    scanf("%d", &medicine_id);

    printf("Enter the quantity ordered: ");
    int quantity;
    scanf("%d", &quantity);

    // Get the current date
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    char date[20];
    strftime(date, sizeof(date), "%Y-%m-%d", tm);

    // Create the new order
    orders[*num_orders].customer_id = customer_id;
    orders[*num_orders].medicine_id = medicine_id;
    orders[*num_orders].quantity = quantity;
    strcpy(orders[*num_orders].date, date);

    // Increment the number of orders
    (*num_orders)++;
}

// Function to print the customer list
void print_customers(customer *customers, int num_customers) {
    printf("\nCustomer List:\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%d. %s\n", i + 1, customers[i].name);
    }
}

// Function to print the medicine list
void print_medicines(medicine *medicines, int num_medicines) {
    printf("\nMedicine List:\n");
    for (int i = 0; i < num_medicines; i++) {
        printf("%d. %s\n", i + 1, medicines[i].name);
    }
}

// Function to print the order list
void print_orders(order *orders, int num_orders) {
    printf("\nOrder List:\n");
    for (int i = 0; i < num_orders; i++) {
        printf("%d. Customer ID: %d, Medicine ID: %d, Quantity: %d, Date: %s\n", i + 1, orders[i].customer_id, orders[i].medicine_id, orders[i].quantity, orders[i].date);
    }
}

// Main function
int main() {
    // Initialize the customer, medicine, and order arrays
    customer customers[100];
    medicine medicines[100];
    order orders[100];

    // Initialize the number of customers, medicines, and orders
    int num_customers = 0;
    int num_medicines = 0;
    int num_orders = 0;

    // Add some sample data
    add_customer(customers, &num_customers);
    add_medicine(medicines, &num_medicines);
    add_order(orders, &num_orders, customers, num_customers, medicines, num_medicines);

    // Print the customer list
    print_customers(customers, num_customers);

    // Print the medicine list
    print_medicines(medicines, num_medicines);

    // Print the order list
    print_orders(orders, num_orders);

    return 0;
}