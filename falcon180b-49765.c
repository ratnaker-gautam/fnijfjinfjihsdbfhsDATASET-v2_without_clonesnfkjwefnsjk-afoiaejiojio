//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_CATEGORY_LENGTH 50
#define MAX_PRICE 10000
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    char category[MAX_CATEGORY_LENGTH];
    float price;
    int quantity;
} Product;

void addProduct(Product *products, int count, char *name, char *description, char *category, float price, int quantity) {
    if (count >= MAX_PRODUCTS) {
        printf("Sorry, cannot add more products. Max limit reached.\n");
        return;
    }

    products[count].name[0] = '\0';
    strncpy(products[count].name, name, MAX_NAME_LENGTH - 1);
    products[count].name[MAX_NAME_LENGTH - 1] = '\0';

    products[count].description[0] = '\0';
    strncpy(products[count].description, description, MAX_DESCRIPTION_LENGTH - 1);
    products[count].description[MAX_DESCRIPTION_LENGTH - 1] = '\0';

    products[count].category[0] = '\0';
    strncpy(products[count].category, category, MAX_CATEGORY_LENGTH - 1);
    products[count].category[MAX_CATEGORY_LENGTH - 1] = '\0';

    products[count].price = price;
    products[count].quantity = quantity;

    count++;
}

void displayProducts(Product *products, int count) {
    printf("Product Name | Description | Category | Price | Quantity\n");
    printf("-------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-30s | %-50s | %-20s | $%.2f | %d\n", products[i].name, products[i].description, products[i].category, products[i].price, products[i].quantity);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int count = 0;

    addProduct(products, count, "Happy T-Shirt", "A t-shirt that makes you happy", "Clothing", 19.99, 100);
    addProduct(products, count, "Joyful Mug", "A mug that brings joy to your day", "Kitchenware", 9.99, 50);
    addProduct(products, count, "Pleasant Pillow", "A pillow that guarantees a good night's sleep", "Bedding", 29.99, 25);

    displayProducts(products, count);

    return 0;
}