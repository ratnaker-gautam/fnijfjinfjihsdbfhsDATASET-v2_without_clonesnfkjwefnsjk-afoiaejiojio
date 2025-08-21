//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 80
#define MAX_DESCRIPTION_LENGTH 200
#define MAX_CATEGORY_LENGTH 50
#define MAX_SUPPLIER_NAME_LENGTH 80
#define MAX_SUPPLIER_ADDRESS_LENGTH 100
#define MAX_SUPPLIER_PHONE_LENGTH 20
#define MAX_SUPPLIER_EMAIL_LENGTH 100
#define MAX_PRICE_LENGTH 10
#define MAX_QUANTITY_LENGTH 10
#define MAX_REORDER_LEVEL_LENGTH 10
#define MAX_TAX_RATE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    char category[MAX_CATEGORY_LENGTH];
    char supplier_name[MAX_SUPPLIER_NAME_LENGTH];
    char supplier_address[MAX_SUPPLIER_ADDRESS_LENGTH];
    char supplier_phone[MAX_SUPPLIER_PHONE_LENGTH];
    char supplier_email[MAX_SUPPLIER_EMAIL_LENGTH];
    char price[MAX_PRICE_LENGTH];
    char quantity[MAX_QUANTITY_LENGTH];
    char reorder_level[MAX_REORDER_LEVEL_LENGTH];
    char tax_rate[MAX_TAX_RATE_LENGTH];
} Product;

int num_products = 0;
Product products[MAX_PRODUCTS];

void add_product() {
    num_products++;
}

void remove_product() {
    num_products--;
}

void display_products() {
    printf("Product Inventory System\n");
    printf("---------------------------------\n");
    printf("| Name           | Description     |\n");
    printf("---------------------------------\n");
    for (int i = 0; i < num_products; i++) {
        printf("| %-20s | %s |\n", products[i].name, products[i].description);
    }
    printf("---------------------------------\n");
}

int main() {
    add_product();
    add_product();
    add_product();
    remove_product();
    remove_product();
    display_products();
    return 0;
}