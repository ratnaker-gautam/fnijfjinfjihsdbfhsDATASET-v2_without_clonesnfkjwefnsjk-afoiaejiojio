//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    char name[50];
    int id;
    char address[100];
    float balance;
} Customer;

int main() {
    // Initialize some products and customers
    Product product1 = {"Aspirin", 10, 0.50};
    Product product2 = {"Ibuprofen", 5, 0.75};
    Product product3 = {"Paracetamol", 15, 0.25};

    Customer customer1 = {"John Doe", 1, "123 Main St.", 100.00};
    Customer customer2 = {"Jane Smith", 2, "456 Elm St.", 200.00};

    // Display the products
    printf("Products:\n");
    printf("Name\t\tQuantity\tPrice\n");
    printf("%s\t%d\t%.2f\n", product1.name, product1.quantity, product1.price);
    printf("%s\t%d\t%.2f\n", product2.name, product2.quantity, product2.price);
    printf("%s\t%d\t%.2f\n", product3.name, product3.quantity, product3.price);

    // Display the customers
    printf("Customers:\n");
    printf("Name\t\tID\tAddress\tBalance\n");
    printf("%s\t%d\t%s\t%.2f\n", customer1.name, customer1.id, customer1.address, customer1.balance);
    printf("%s\t%d\t%s\t%.2f\n", customer2.name, customer2.id, customer2.address, customer2.balance);

    // Sell a product to a customer
    int customer_id = 1;
    int product_id = 0;

    printf("Selling product %d (%s) to customer %d (%s)...\n", product_id, product1.name, customer_id, customer1.name);

    if (product_id >= 0 && product_id <= 2 && customer_id >= 1 && customer_id <= 2) {
        if (product1.quantity > 0 && customer1.balance >= product1.price) {
            product1.quantity--;
            customer1.balance -= product1.price;
            printf("Success!\n");
        } else {
            printf("Insufficient quantity or funds.\n");
        }
    } else {
        printf("Invalid product or customer ID.\n");
    }

    // End the program
    printf("\nDone.\n");
    return 0;
}