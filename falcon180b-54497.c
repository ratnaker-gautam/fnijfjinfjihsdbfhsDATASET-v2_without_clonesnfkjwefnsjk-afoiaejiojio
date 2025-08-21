//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CUSTOMERS 100

typedef struct {
    char name[50];
    int id;
    float price;
} Product;

typedef struct {
    char name[50];
    int id;
    float balance;
} Customer;

Product products[MAX_PRODUCTS];
Customer customers[MAX_CUSTOMERS];

int num_products = 0;
int num_customers = 0;

void add_product(Product* p) {
    strcpy(products[num_products].name, p->name);
    products[num_products].id = p->id;
    products[num_products].price = p->price;
    num_products++;
}

void add_customer(Customer* c) {
    strcpy(customers[num_customers].name, c->name);
    customers[num_customers].id = c->id;
    customers[num_customers].balance = c->balance;
    num_customers++;
}

void print_products() {
    printf("Products:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d. %s - $%.2f\n", i+1, products[i].name, products[i].price);
    }
}

void print_customers() {
    printf("Customers:\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%d. %s - Balance: $%.2f\n", i+1, customers[i].name, customers[i].balance);
    }
}

int main() {
    add_product(&(Product){ "Apple", 1, 0.50 });
    add_product(&(Product){ "Banana", 2, 0.25 });
    add_product(&(Product){ "Cherry", 3, 0.75 });

    add_customer(&(Customer){ "Alice", 1, 100.00 });
    add_customer(&(Customer){ "Bob", 2, 50.00 });
    add_customer(&(Customer){ "Charlie", 3, 25.00 });

    print_products();
    print_customers();

    return 0;
}