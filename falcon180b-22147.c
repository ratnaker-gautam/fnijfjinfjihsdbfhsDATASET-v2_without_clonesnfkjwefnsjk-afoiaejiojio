//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CATEGORIES 10
#define MAX_CUSTOMERS 50

typedef struct {
    char name[50];
    int price;
    int quantity;
    int category;
} Product;

typedef struct {
    char name[50];
    int credit_limit;
    int balance;
} Customer;

typedef struct {
    char name[50];
    int id;
} Category;

Product products[MAX_PRODUCTS];
Category categories[MAX_CATEGORIES];
Customer customers[MAX_CUSTOMERS];

void addProduct(Product* product) {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (products[i].name[0] == '\0') {
            strcpy(products[i].name, product->name);
            products[i].price = product->price;
            products[i].quantity = product->quantity;
            products[i].category = product->category;
            return;
        }
    }
    printf("Product limit reached.\n");
}

void addCategory(Category* category) {
    int i;
    for (i = 0; i < MAX_CATEGORIES; i++) {
        if (categories[i].name[0] == '\0') {
            strcpy(categories[i].name, category->name);
            categories[i].id = i;
            return;
        }
    }
    printf("Category limit reached.\n");
}

void addCustomer(Customer* customer) {
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].name[0] == '\0') {
            strcpy(customers[i].name, customer->name);
            customers[i].credit_limit = customer->credit_limit;
            customers[i].balance = customer->balance;
            return;
        }
    }
    printf("Customer limit reached.\n");
}

void displayProducts() {
    int i;
    printf("Product ID\tProduct Name\tPrice\tQuantity\tCategory\n");
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (products[i].name[0]!= '\0') {
            printf("%d\t%s\t%d\t%d\t%d\n", i, products[i].name, products[i].price, products[i].quantity, products[i].category);
        }
    }
}

void displayCustomers() {
    int i;
    printf("Customer ID\tCustomer Name\tCredit Limit\tBalance\n");
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].name[0]!= '\0') {
            printf("%d\t%s\t%d\t%d\n", i, customers[i].name, customers[i].credit_limit, customers[i].balance);
        }
    }
}

int main() {
    Product product1 = {"Product 1", 100, 50, 1};
    Product product2 = {"Product 2", 200, 30, 2};
    Category category1 = {"Category 1", 1};
    Category category2 = {"Category 2", 2};
    Customer customer1 = {"Customer 1", 1000, 0};
    Customer customer2 = {"Customer 2", 2000, 0};

    addProduct(&product1);
    addProduct(&product2);
    addCategory(&category1);
    addCategory(&category2);
    addCustomer(&customer1);
    addCustomer(&customer2);

    displayProducts();
    displayCustomers();

    return 0;
}