//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50

typedef struct product {
    char name[MAX_NAME_LEN];
    int stock;
    float price;
} product_t;

product_t inventory[MAX_PRODUCTS];

void print_menu() {
    printf("\n*********************************\n");
    printf("* Product Inventory System         *\n");
    printf("* 1. Add Product                  *\n");
    printf("* 2. Remove Product                *\n");
    printf("* 3. View Inventory                *\n");
    printf("* 4. Quit                         *\n");
    printf("*********************************\n");
}

void add_product(int index) {
    printf("Enter product name: ");
    scanf("%s", inventory[index].name);
    printf("Enter stock level: ");
    scanf("%d", &inventory[index].stock);
    printf("Enter price: ");
    scanf("%f", &inventory[index].price);
}

void remove_product(int index) {
    inventory[index].stock = 0;
}

void view_inventory() {
    printf("\nCURRENT INVENTORY:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].stock > 0) {
            printf("%s - Stock: %d, Price: %.2f\n", inventory[i].name, inventory[i].stock, inventory[i].price);
        }
    }
}

int main() {
    int choice, index;

    for (index = 0; index < MAX_PRODUCTS; index++) {
        inventory[index].stock = 0;
    }

    while (1) {
        print_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter index for new product: ");
                scanf("%d", &index);
                add_product(index);
                break;
            case 2:
                printf("Enter index of product to remove: ");
                scanf("%d", &index);
                remove_product(index);
                break;
            case 3:
                view_inventory();
                break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}