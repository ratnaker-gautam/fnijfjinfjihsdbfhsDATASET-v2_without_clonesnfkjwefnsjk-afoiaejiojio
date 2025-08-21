//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: systematic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

struct Customer {
    char name[50];
    char phone[15];
    char address[100];
};

struct Product {
    char name[50];
    char price[10];
    char quantity[5];
};

struct Order {
    int id;
    int customer_id;
    int product_id;
    int quantity;
};

int main() {
    // Create arrays to store customers, products, and orders
    struct Customer customers[10];
    struct Product products[10];
    struct Order orders[10];

    // Initialize customers, products, and orders
    srand(time(NULL));
    for(int i=0; i<10; i++) {
        strcpy(customers[i].name, "Customer ");
        strcpy(customers[i].phone, "9999999999");
        strcpy(customers[i].address, "123 Main St");
        strcpy(products[i].name, "Product ");
        strcpy(products[i].price, "1000");
        strcpy(products[i].quantity, "10");
        orders[i].id = i+1;
        orders[i].customer_id = i+1;
        orders[i].product_id = i+1;
        orders[i].quantity = 1;
    }

    // Display the customers, products, and orders
    printf("Customers:\n");
    for(int i=0; i<10; i++) {
        printf("%s, %s, %s\n", customers[i].name, customers[i].phone, customers[i].address);
    }
    printf("Products:\n");
    for(int i=0; i<10; i++) {
        printf("%s, %s, %s\n", products[i].name, products[i].price, products[i].quantity);
    }
    printf("Orders:\n");
    for(int i=0; i<10; i++) {
        printf("%d, %d, %d, %d\n", orders[i].id, orders[i].customer_id, orders[i].product_id, orders[i].quantity);
    }

    return 0;
}