//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[20];
    int quantity;
    int price;
} Product;

typedef struct {
    char name[50];
    int quantity;
} Order;

Product products[MAX_SIZE];
int num_products = 0;

void add_product(Product* product) {
    num_products++;
    products[num_products-1] = *product;
}

void display_products() {
    printf("Product ID | Product Name | Quantity | Price\n");
    for(int i=0; i<num_products; i++) {
        printf("%d | %s | %d | %d\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
    }
}

void place_order(Order* order) {
    int found = 0;
    for(int i=0; i<num_products; i++) {
        if(strcmp(products[i].name, order->name) == 0) {
            products[i].quantity -= order->quantity;
            found = 1;
            break;
        }
    }
    if(!found) {
        printf("Product not found.\n");
    }
}

int main() {
    Product p1 = {1, "Apple", 100, 50};
    Product p2 = {2, "Banana", 200, 25};
    Product p3 = {3, "Cherry", 300, 75};

    add_product(&p1);
    add_product(&p2);
    add_product(&p3);

    display_products();

    Order o1 = {"Apple", 50};
    place_order(&o1);

    display_products();

    return 0;
}