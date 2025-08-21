//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STORE_SIZE 1000
#define MAX_PRODUCT_SIZE 100
#define MAX_CUSTOMER_SIZE 1000

typedef struct {
    char name[50];
    int quantity;
    double price;
} Product;

typedef struct {
    char name[50];
    int age;
    char address[100];
} Customer;

typedef struct {
    char name[50];
    int no_of_products;
    Product products[MAX_PRODUCT_SIZE];
} Store;

void addProduct(Product* product, int index) {
    printf("Enter the name of the product: ");
    scanf("%s", product->name);
    printf("Enter the quantity of the product: ");
    scanf("%d", &product->quantity);
    printf("Enter the price of the product: ");
    scanf("%lf", &product->price);
}

void displayProducts(Product* products, int quantity) {
    printf("Product Name\tQuantity\tPrice\n");
    for (int i = 0; i < quantity; i++) {
        printf("%s\t%d\t%.2lf\n", products[i].name, products[i].quantity, products[i].price);
    }
}

void addCustomer(Customer* customer, int index) {
    printf("Enter the name of the customer: ");
    scanf("%s", customer->name);
    printf("Enter the age of the customer: ");
    scanf("%d", &customer->age);
    printf("Enter the address of the customer: ");
    scanf("%s", customer->address);
}

void displayCustomers(Customer* customers, int quantity) {
    printf("Customer Name\tAge\tAddress\n");
    for (int i = 0; i < quantity; i++) {
        printf("%s\t%d\t%s\n", customers[i].name, customers[i].age, customers[i].address);
    }
}

void addStore(Store* store, int index) {
    printf("Enter the name of the store: ");
    scanf("%s", store->name);
    printf("Enter the number of products in the store: ");
    scanf("%d", &store->no_of_products);
    for (int i = 0; i < store->no_of_products; i++) {
        addProduct(&store->products[i], i);
    }
}

void displayStores(Store* stores, int quantity) {
    for (int i = 0; i < quantity; i++) {
        printf("Store Name: %s\n", stores[i].name);
        printf("No. of products: %d\n", stores[i].no_of_products);
        displayProducts(stores[i].products, stores[i].no_of_products);
        printf("\n");
    }
}

int main() {
    int num_stores;
    printf("Enter the number of stores: ");
    scanf("%d", &num_stores);

    Store stores[num_stores];

    for (int i = 0; i < num_stores; i++) {
        addStore(&stores[i], i);
    }

    displayStores(stores, num_stores);

    return 0;
}