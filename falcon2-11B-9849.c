//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char name[50];
    float price;
    int quantity;
} Product;

typedef struct {
    int id;
    char name[50];
    float price;
    int quantity;
} Supplier;

typedef struct {
    int id;
    char name[50];
    int age;
} Customer;

int main() {
    printf("Welcome to the Medical Store Management System!\n");
    
    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Add a product\n");
        printf("2. Add a supplier\n");
        printf("3. Add a customer\n");
        printf("4. View all products\n");
        printf("5. View all suppliers\n");
        printf("6. View all customers\n");
        printf("7. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                addSupplier();
                break;
            case 3:
                addCustomer();
                break;
            case 4:
                viewProducts();
                break;
            case 5:
                viewSuppliers();
                break;
            case 6:
                viewCustomers();
                break;
            case 7:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 7);
    
    return 0;
}

void addProduct() {
    Product product;
    
    printf("Enter the product ID: ");
    scanf("%d", &product.id);
    
    printf("Enter the product name: ");
    scanf(" %[^\n]", product.name);
    
    printf("Enter the product price: ");
    scanf(" %f", &product.price);
    
    printf("Enter the product quantity: ");
    scanf("%d", &product.quantity);
    
    printf("Product added successfully!\n");
}

void addSupplier() {
    Supplier supplier;
    
    printf("Enter the supplier ID: ");
    scanf("%d", &supplier.id);
    
    printf("Enter the supplier name: ");
    scanf(" %[^\n]", supplier.name);
    
    printf("Supplier added successfully!\n");
}

void addCustomer() {
    Customer customer;
    
    printf("Enter the customer ID: ");
    scanf("%d", &customer.id);
    
    printf("Enter the customer name: ");
    scanf(" %[^\n]", customer.name);
    
    printf("Enter the customer age: ");
    scanf("%d", &customer.age);
    
    printf("Customer added successfully!\n");
}

void viewProducts() {
    Product product;
    int i = 0;
    
    printf("Product ID\tProduct Name\tPrice\tQuantity\n");
    while (i < 5) {
        printf("%d\t%s\t%.2f\t%d\n", product.id, product.name, product.price, product.quantity);
        i++;
    }
}

void viewSuppliers() {
    Supplier supplier;
    int i = 0;
    
    printf("Supplier ID\tSupplier Name\n");
    while (i < 5) {
        printf("%d\t%s\n", supplier.id, supplier.name);
        i++;
    }
}

void viewCustomers() {
    Customer customer;
    int i = 0;
    
    printf("Customer ID\tCustomer Name\tAge\n");
    while (i < 5) {
        printf("%d\t%s\t%d\n", customer.id, customer.name, customer.age);
        i++;
    }
}