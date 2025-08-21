//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_TYPES 100
#define MAX_PRODUCTS_PER_TYPE 1000
#define MAX_ORDERS 10000

typedef struct {
    char name[50];
    int quantity;
} product;

typedef struct {
    char name[50];
    product products[MAX_PRODUCTS_PER_TYPE];
    int num_products;
} product_type;

typedef struct {
    char name[50];
    product_type types[MAX_PRODUCT_TYPES];
    int num_types;
} warehouse;

void generate_random_string(char* str, int len) {
    for (int i = 0; i < len; i++) {
        str[i] = 'a' + rand() % 26;
    }
    str[len] = '\0';
}

int main() {
    srand(time(NULL));

    warehouse w;
    w.num_types = 0;

    for (int i = 0; i < MAX_PRODUCT_TYPES; i++) {
        product_type pt;
        pt.num_products = 0;

        for (int j = 0; j < MAX_PRODUCTS_PER_TYPE; j++) {
            product p;
            generate_random_string(p.name, 10);
            p.quantity = rand() % 100;

            pt.products[j] = p;
            pt.num_products++;
        }

        generate_random_string(pt.name, 10);
        w.types[i] = pt;
        w.num_types++;
    }

    int choice;
    do {
        printf("1. Add product\n");
        printf("2. Remove product\n");
        printf("3. View products\n");
        printf("4. Place order\n");
        printf("5. View orders\n");
        printf("6. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Add product
                break;
            case 2:
                // Remove product
                break;
            case 3:
                // View products
                for (int i = 0; i < w.num_types; i++) {
                    for (int j = 0; j < w.types[i].num_products; j++) {
                        printf("%s: %s (%d)\n", w.types[i].name, w.types[i].products[j].name, w.types[i].products[j].quantity);
                    }
                }
                break;
            case 4:
                // Place order
                break;
            case 5:
                // View orders
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (1);

    return 0;
}