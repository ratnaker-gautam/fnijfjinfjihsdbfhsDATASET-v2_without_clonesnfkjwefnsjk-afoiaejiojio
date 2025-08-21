//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    int quantity;
    float price;
} product_t;

product_t products[MAX_PRODUCTS];
int num_products = 0;

void add_product(char* name, char* description, int quantity, float price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Max products reached\n");
        return;
    }
    strcpy(products[num_products].name, name);
    strcpy(products[num_products].description, description);
    products[num_products].quantity = quantity;
    products[num_products].price = price;
    num_products++;
}

void update_product(int index, char* name, char* description, int quantity, float price) {
    if (index >= 0 && index < num_products) {
        strcpy(products[index].name, name);
        strcpy(products[index].description, description);
        products[index].quantity = quantity;
        products[index].price = price;
    } else {
        printf("Error: Invalid product index\n");
    }
}

void delete_product(int index) {
    if (index >= 0 && index < num_products) {
        num_products--;
        for (int i = index; i < num_products; i++) {
            products[i] = products[i+1];
        }
    } else {
        printf("Error: Invalid product index\n");
    }
}

void display_products() {
    printf("Product ID | Name | Description | Quantity | Price\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d | %s | %s | %d | %.2f\n", i+1, products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

void search_product(char* name) {
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index >= 0) {
        printf("Product found:\n");
        printf("ID: %d\n", index+1);
        printf("Name: %s\n", products[index].name);
        printf("Description: %s\n", products[index].description);
        printf("Quantity: %d\n", products[index].quantity);
        printf("Price: %.2f\n", products[index].price);
    } else {
        printf("Product not found.\n");
    }
}

int main() {
    add_product("Product 1", "Description 1", 10, 5.99);
    add_product("Product 2", "Description 2", 20, 9.99);
    add_product("Product 3", "Description 3", 30, 7.99);
    display_products();
    update_product(1, "Updated Product 1", "Updated Description 1", 5, 6.99);
    delete_product(2);
    search_product("Product 2");
    return 0;
}