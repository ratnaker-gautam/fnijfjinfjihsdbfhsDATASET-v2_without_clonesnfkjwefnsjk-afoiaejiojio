//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 200
#define MAX_QUANTITY 1000
#define MAX_PRICE 1000000

struct product {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    int quantity;
    double price;
};

int num_products = 0;
struct product products[MAX_PRODUCTS];

void add_product() {
    printf("Enter product name: ");
    scanf("%s", products[num_products].name);
    printf("Enter product description: ");
    scanf("%s", products[num_products].description);
    printf("Enter product quantity: ");
    scanf("%d", &products[num_products].quantity);
    printf("Enter product price: ");
    scanf("%lf", &products[num_products].price);
    num_products++;
}

void remove_product() {
    int index;
    printf("Enter product index: ");
    scanf("%d", &index);
    if (index >= 0 && index < num_products) {
        num_products--;
        for (int i = index; i < num_products; i++) {
            strcpy(products[i].name, products[i+1].name);
            strcpy(products[i].description, products[i+1].description);
            products[i].quantity = products[i+1].quantity;
            products[i].price = products[i+1].price;
        }
    } else {
        printf("Invalid product index.\n");
    }
}

void display_products() {
    printf("\nProduct List:\n");
    printf("--------------------\n");
    printf("ID\tName\tDescription\tQuantity\tPrice\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d\t%s\t%s\t%d\t$%.2lf\n", i+1, products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

void update_product() {
    int index;
    printf("Enter product index: ");
    scanf("%d", &index);
    if (index >= 0 && index < num_products) {
        printf("Enter new product name: ");
        scanf("%s", products[index].name);
        printf("Enter new product description: ");
        scanf("%s", products[index].description);
        printf("Enter new product quantity: ");
        scanf("%d", &products[index].quantity);
        printf("Enter new product price: ");
        scanf("%lf", &products[index].price);
    } else {
        printf("Invalid product index.\n");
    }
}

int main() {
    int choice;
    while (1) {
        printf("\nProduct Inventory System\n");
        printf("------------------------\n");
        printf("1. Add product\n");
        printf("2. Remove product\n");
        printf("3. Display products\n");
        printf("4. Update product\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_product();
                break;
            case 2:
                remove_product();
                break;
            case 3:
                display_products();
                break;
            case 4:
                update_product();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}