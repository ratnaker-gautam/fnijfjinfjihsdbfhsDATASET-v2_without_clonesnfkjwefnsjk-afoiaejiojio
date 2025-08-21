//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000 // Maximum number of products that can be stored in the warehouse
#define MAX_PRODUCT_NAME_LEN 50 // Maximum length of a product name
#define MAX_PRODUCT_QUANTITY 100 // Maximum quantity of a product that can be stored in the warehouse

typedef struct {
    char name[MAX_PRODUCT_NAME_LEN];
    int quantity;
} Product;

int main() {
    int choice, num_products;
    char input[100];

    // Initialize the warehouse with empty products
    Product warehouse[MAX_WAREHOUSE_SIZE];
    for (int i = 0; i < MAX_WAREHOUSE_SIZE; i++) {
        strcpy(warehouse[i].name, "");
        warehouse[i].quantity = 0;
    }

    do {
        printf("\nWarehouse Management System\n");
        printf("1. Add product\n2. Remove product\n3. Display products\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter product name: ");
            scanf("%s", input);
            for (int i = 0; i < MAX_WAREHOUSE_SIZE; i++) {
                if (strcmp(warehouse[i].name, "") == 0) {
                    strcpy(warehouse[i].name, input);
                    warehouse[i].quantity = 0;
                    printf("\nProduct added successfully!\n");
                    break;
                }
            }
            break;
        case 2:
            printf("Enter product name to remove: ");
            scanf("%s", input);
            for (int i = 0; i < MAX_WAREHOUSE_SIZE; i++) {
                if (strcmp(warehouse[i].name, input) == 0) {
                    strcpy(warehouse[i].name, "");
                    warehouse[i].quantity = 0;
                    printf("\nProduct removed successfully!\n");
                    break;
                }
            }
            break;
        case 3:
            printf("\nList of products:\n");
            num_products = 0;
            for (int i = 0; i < MAX_WAREHOUSE_SIZE; i++) {
                if (strcmp(warehouse[i].name, "")!= 0) {
                    printf("%d. %s - %d units\n", ++num_products, warehouse[i].name, warehouse[i].quantity);
                }
            }
            break;
        case 4:
            printf("\nExiting program...\n");
            break;
        default:
            printf("\nInvalid choice! Please try again.\n");
        }
    } while (choice!= 4);

    return 0;
}