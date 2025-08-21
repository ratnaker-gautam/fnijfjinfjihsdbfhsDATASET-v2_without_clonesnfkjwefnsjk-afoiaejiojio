//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    int quantity;
    float price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(Product* p) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strcpy(products[num_products].name, p->name);
    strcpy(products[num_products].description, p->description);
    products[num_products].quantity = p->quantity;
    products[num_products].price = p->price;

    num_products++;
}

void remove_product(int index) {
    if (index >= num_products || index < 0) {
        printf("Error: Invalid product index.\n");
        return;
    }

    num_products--;
    for (int i = index; i < num_products; i++) {
        strcpy(products[i].name, products[i+1].name);
        strcpy(products[i].description, products[i+1].description);
        products[i].quantity = products[i+1].quantity;
        products[i].price = products[i+1].price;
    }
}

void display_products() {
    printf("Product Inventory:\n");
    printf("--------------------\n");

    for (int i = 0; i < num_products; i++) {
        printf("%d. Name: %s\n", i+1, products[i].name);
        printf("Description: %s\n", products[i].description);
        printf("Quantity: %d\n", products[i].quantity);
        printf("Price: $%.2f\n\n", products[i].price);
    }
}

int main() {
    Product p1 = {"Apple", "Fresh and juicy", 100, 0.99};
    Product p2 = {"Banana", "Yellow and ripe", 50, 0.49};
    Product p3 = {"Orange", "Sweet and tangy", 25, 0.69};

    add_product(&p1);
    add_product(&p2);
    add_product(&p3);

    display_products();

    remove_product(1);

    display_products();

    return 0;
}