//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 200
#define MAX_PRICE 1000000

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    int price;
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(Product *product) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: No more space for products.\n");
        return;
    }
    strcpy(products[num_products].name, product->name);
    strcpy(products[num_products].description, product->description);
    products[num_products].price = product->price;
    products[num_products].quantity = product->quantity;
    num_products++;
}

void remove_product(int index) {
    if (index < 0 || index >= num_products) {
        printf("Error: Invalid product index.\n");
        return;
    }
    num_products--;
    for (int i = index; i < num_products; i++) {
        products[i] = products[i+1];
    }
}

void print_products() {
    printf("Product Inventory:\n");
    printf("------------------\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d. %s - $%d\n", i+1, products[i].name, products[i].price);
        printf("Description: %s\n", products[i].description);
        printf("Quantity: %d\n", products[i].quantity);
        printf("\n");
    }
}

void search_product(char *name) {
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Product not found.\n");
    } else {
        printf("Product found:\n");
        printf("Name: %s\n", products[index].name);
        printf("Description: %s\n", products[index].description);
        printf("Price: $%d\n", products[index].price);
        printf("Quantity: %d\n", products[index].quantity);
    }
}

int main() {
    Product p1 = {"iPhone", "Apple smartphone", 999, 10};
    add_product(&p1);

    Product p2 = {"Galaxy S20", "Samsung smartphone", 999, 20};
    add_product(&p2);

    print_products();

    search_product("iPhone");

    remove_product(0);

    print_products();

    return 0;
}