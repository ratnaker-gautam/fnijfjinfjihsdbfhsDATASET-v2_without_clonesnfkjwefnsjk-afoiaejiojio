//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_PRODUCTS 100
#define MAX_CUSTOMERS 100

// Structure to represent a customer
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float balance;
} Customer;

// Structure to represent a product
typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} Product;

// Structure to represent a sale
typedef struct {
    Customer customer;
    Product product;
    float quantity;
    float total;
} Sale;

// Function to add a customer
void addCustomer(Customer customers[], int *count, char *name, int age, float balance) {
    strcpy(customers[*count].name, name);
    customers[*count].age = age;
    customers[*count].balance = balance;
    (*count)++;
}

// Function to add a product
void addProduct(Product products[], int *count, char *name, float price) {
    strcpy(products[*count].name, name);
    products[*count].price = price;
    (*count)++;
}

// Function to add a sale
void addSale(Sale sales[], int *count, Customer customer, Product product, float quantity, float total) {
    sales[*count].customer = customer;
    sales[*count].product = product;
    sales[*count].quantity = quantity;
    sales[*count].total = total;
    (*count)++;
}

// Function to calculate the total revenue
float calculateTotalRevenue(Sale sales[], int count) {
    float total = 0;
    for (int i = 0; i < count; i++) {
        total += sales[i].total;
    }
    return total;
}

// Function to print the sales
void printSales(Sale sales[], int count) {
    printf("Sales:\n");
    for (int i = 0; i < count; i++) {
        printf("Customer: %s (%d)\n", sales[i].customer.name, sales[i].customer.age);
        printf("Product: %s (%f)\n", sales[i].product.name, sales[i].product.price);
        printf("Quantity: %f\n", sales[i].quantity);
        printf("Total: %f\n", sales[i].total);
    }
}

int main() {
    // Initialize customer and product arrays
    Customer customers[MAX_CUSTOMERS];
    Product products[MAX_PRODUCTS];
    Sale sales[MAX_PRODUCTS];
    int customerCount = 0;
    int productCount = 0;
    int saleCount = 0;

    // Add customers and products
    addCustomer(customers, &customerCount, "John", 25, 500.00);
    addCustomer(customers, &customerCount, "Jane", 30, 1000.00);
    addCustomer(customers, &customerCount, "Bob", 40, 2000.00);
    addProduct(products, &productCount, "Apple", 5.00);
    addProduct(products, &productCount, "Banana", 3.00);
    addProduct(products, &productCount, "Orange", 4.00);

    // Add sales
    addSale(sales, &saleCount, customers[0], products[0], 10, 50.00);
    addSale(sales, &saleCount, customers[0], products[1], 20, 60.00);
    addSale(sales, &saleCount, customers[1], products[2], 30, 120.00);
    addSale(sales, &saleCount, customers[2], products[0], 40, 200.00);

    // Calculate total revenue
    float totalRevenue = calculateTotalRevenue(sales, saleCount);
    printf("Total Revenue: %f\n", totalRevenue);

    // Print sales
    printSales(sales, saleCount);

    return 0;
}