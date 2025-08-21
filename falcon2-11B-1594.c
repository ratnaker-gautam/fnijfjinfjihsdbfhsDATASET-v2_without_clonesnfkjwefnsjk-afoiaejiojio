//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: genius
#include <stdio.h>
#include <stdlib.h>

typedef struct product_t {
    char name[50];
    float price;
    int quantity;
} Product;

void add_product(Product *products, int *num_products, char *name, float price, int quantity) {
    Product new_product = {
       .name = name,
       .price = price,
       .quantity = quantity
    };
    products[*num_products] = new_product;
    (*num_products)++;
}

void remove_product(Product *products, int *num_products, char *name) {
    for (int i = 0; i < *num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < *num_products - 1; j++) {
                products[j] = products[j + 1];
            }
            (*num_products)--;
            return;
        }
    }
    printf("Product not found\n");
}

void display_products(Product *products, int num_products) {
    printf("Product Name\tPrice\tQuantity\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s\t%.2f\t%d\n", products[i].name, products[i].price, products[i].quantity);
    }
}

int main() {
    Product products[100];
    int num_products = 0;
    
    add_product(products, &num_products, "Apple", 0.5, 50);
    add_product(products, &num_products, "Banana", 0.3, 100);
    add_product(products, &num_products, "Cherry", 0.4, 75);
    
    display_products(products, num_products);
    
    remove_product(products, &num_products, "Apple");
    
    display_products(products, num_products);
    
    return 0;
}