//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    int id;
    char name[100];
    int quantity;
    double price;
} product;

typedef struct {
    int product_id;
    int quantity;
} sale;

void add_product(product *inventory, int *count, product new_product) {
    inventory[*count] = new_product;
    (*count)++;
}

void remove_product(product *inventory, int *count, int product_id) {
    for (int i = 0; i < *count; i++) {
        if (inventory[i].id == product_id) {
            for (int j = i; j < *count - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            (*count)--;
            return;
        }
    }
}

void update_product(product *inventory, int count, int product_id, product updated_product) {
    for (int i = 0; i < count; i++) {
        if (inventory[i].id == product_id) {
            inventory[i] = updated_product;
            return;
        }
    }
}

void print_inventory(product *inventory, int count) {
    printf("Product Inventory:\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d, Name: %s, Quantity: %d, Price: %.2f\n", inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

void add_sale(sale *sales, int *sale_count, sale new_sale) {
    sales[*sale_count] = new_sale;
    (*sale_count)++;
}

void remove_sale(sale *sales, int *sale_count, int sale_id) {
    for (int i = 0; i < *sale_count; i++) {
        if (sales[i].product_id == sale_id) {
            for (int j = i; j < *sale_count - 1; j++) {
                sales[j] = sales[j + 1];
            }
            (*sale_count)--;
            return;
        }
    }
}

void print_sales(sale *sales, int sale_count) {
    printf("Sales History:\n");
    for (int i = 0; i < sale_count; i++) {
        printf("Product ID: %d, Quantity: %d\n", sales[i].product_id, sales[i].quantity);
    }
}

int main() {
    product inventory[100];
    int inventory_count = 0;

    sale sales[100];
    int sale_count = 0;

    int choice;
    do {
        printf("\nProduct Inventory System\n");
        printf("1. Add Product\n");
        printf("2. Remove Product\n");
        printf("3. Update Product\n");
        printf("4. Print Inventory\n");
        printf("5. Add Sale\n");
        printf("6. Remove Sale\n");
        printf("7. Print Sales History\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                product new_product;
                printf("Enter product ID: ");
                scanf("%d", &new_product.id);
                printf("Enter product name: ");
                scanf("%s", new_product.name);
                printf("Enter product quantity: ");
                scanf("%d", &new_product.quantity);
                printf("Enter product price: ");
                scanf("%lf", &new_product.price);
                add_product(inventory, &inventory_count, new_product);
                break;
            case 2:
                int product_id;
                printf("Enter product ID to remove: ");
                scanf("%d", &product_id);
                remove_product(inventory, &inventory_count, product_id);
                break;
            case 3:
                product updated_product;
                printf("Enter product ID to update: ");
                scanf("%d", &updated_product.id);
                printf("Enter product name: ");
                scanf("%s", updated_product.name);
                printf("Enter product quantity: ");
                scanf("%d", &updated_product.quantity);
                printf("Enter product price: ");
                scanf("%lf", &updated_product.price);
                update_product(inventory, inventory_count, updated_product.id, updated_product);
                break;
            case 4:
                print_inventory(inventory, inventory_count);
                break;
            case 5:
                sale new_sale;
                printf("Enter product ID: ");
                scanf("%d", &new_sale.product_id);
                printf("Enter quantity sold: ");
                scanf("%d", &new_sale.quantity);
                add_sale(sales, &sale_count, new_sale);
                break;
            case 6:
                int sale_id;
                printf("Enter sale ID to remove: ");
                scanf("%d", &sale_id);
                remove_sale(sales, &sale_count, sale_id);
                break;
            case 7:
                print_sales(sales, sale_count);
                break;
            case 8:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please enter a number between 1 and 8.\n");
        }
    } while (choice != 8);

    return 0;
}