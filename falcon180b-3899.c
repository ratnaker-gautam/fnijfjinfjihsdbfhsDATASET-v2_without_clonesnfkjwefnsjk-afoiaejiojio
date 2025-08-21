//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 200

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    int quantity;
    double price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product() {
    num_products++;
}

void remove_product(int id) {
    for (int i = 0; i < num_products; i++) {
        if (products[i].id == id) {
            num_products--;
            for (int j = i; j < num_products; j++) {
                products[j] = products[j + 1];
            }
            break;
        }
    }
}

void update_product(int id, char* name, char* description, int quantity, double price) {
    for (int i = 0; i < num_products; i++) {
        if (products[i].id == id) {
            strcpy(products[i].name, name);
            strcpy(products[i].description, description);
            products[i].quantity = quantity;
            products[i].price = price;
            break;
        }
    }
}

void display_products() {
    printf("ID\tName\tDescription\tQuantity\tPrice\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d\t%s\t%s\t%d\t%.2f\n", products[i].id, products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

int main() {
    add_product();
    add_product();
    add_product();

    display_products();

    remove_product(1);

    display_products();

    update_product(1, "New Name", "New Description", 100, 50.0);

    display_products();

    return 0;
}