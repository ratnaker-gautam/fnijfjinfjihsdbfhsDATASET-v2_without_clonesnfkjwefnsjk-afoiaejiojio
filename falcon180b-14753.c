//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    int quantity;
    float price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(Product* p) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Too many products.\n");
        return;
    }
    strcpy(products[num_products].name, p->name);
    strcpy(products[num_products].description, p->description);
    products[num_products].quantity = p->quantity;
    products[num_products].price = p->price;
    num_products++;
}

void remove_product(int index) {
    if (index < 0 || index >= num_products) {
        printf("Error: Invalid product index.\n");
        return;
    }
    num_products--;
    for (int i = index; i < num_products; i++) {
        products[i] = products[i + 1];
    }
}

void update_product(int index, Product* p) {
    if (index < 0 || index >= num_products) {
        printf("Error: Invalid product index.\n");
        return;
    }
    strcpy(products[index].name, p->name);
    strcpy(products[index].description, p->description);
    products[index].quantity = p->quantity;
    products[index].price = p->price;
}

void display_products() {
    printf("Product Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d. %s - %s (%d in stock) - $%.2f\n", i + 1, products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

int main() {
    add_product(&(Product){.name = "Widget",.description = "A useful widget",.quantity = 100,.price = 1.99 });
    add_product(&(Product){.name = "Gizmo",.description = "A cool gizmo",.quantity = 50,.price = 3.49 });
    display_products();
    remove_product(1);
    update_product(0, &(Product){.name = "New Widget",.description = "An updated widget",.quantity = 75,.price = 2.49 });
    display_products();
    return 0;
}