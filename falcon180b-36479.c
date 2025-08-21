//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100
#define MAX_PRICE_DECIMALS 2

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    float price;
    int quantity;
    int reorder_level;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(Product *product) {
    num_products++;
    strcpy(products[num_products - 1].name, product->name);
    strcpy(products[num_products - 1].description, product->description);
    products[num_products - 1].price = product->price;
    products[num_products - 1].quantity = product->quantity;
    products[num_products - 1].reorder_level = product->reorder_level;
}

void print_products() {
    printf("Product Name\tDescription\tPrice\tQuantity\tReorder Level\n");
    for (int i = 0; i < num_products; i++) {
        printf("%-50s\t%-100s\t%.2f\t%d\t%d\n",
               products[i].name, products[i].description, products[i].price,
               products[i].quantity, products[i].reorder_level);
    }
}

int main() {
    add_product(&(Product){
       .name = "Widget",
       .description = "A useful thingamajig",
       .price = 9.99,
       .quantity = 100,
       .reorder_level = 20
    });

    add_product(&(Product){
       .name = "Sprocket",
       .description = "A thing that goes round and round",
       .price = 4.99,
       .quantity = 200,
       .reorder_level = 50
    });

    print_products();

    return 0;
}