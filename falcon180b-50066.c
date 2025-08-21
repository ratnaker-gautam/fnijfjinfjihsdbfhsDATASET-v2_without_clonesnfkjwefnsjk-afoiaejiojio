//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_SIZE 1000

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} product;

typedef struct {
    int id;
    char name[50];
    int size;
    product products[MAX_WAREHOUSE_SIZE];
} warehouse;

void createWarehouse(warehouse *w) {
    printf("Enter warehouse name: ");
    scanf("%s", w->name);
    printf("Enter warehouse size: ");
    scanf("%d", &w->size);
}

void createProduct(product *p) {
    printf("Enter product ID: ");
    scanf("%d", &p->id);
    printf("Enter product name: ");
    scanf("%s", p->name);
    printf("Enter product quantity: ");
    scanf("%d", &p->quantity);
    printf("Enter product price: ");
    scanf("%f", &p->price);
}

void addProduct(warehouse *w, product *p) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (w->products[i].id == 0) {
            w->products[i] = *p;
            break;
        }
    }
}

void displayProducts(warehouse *w) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (w->products[i].id!= 0) {
            printf("%d. %s - %d units - $%.2f\n", w->products[i].id, w->products[i].name, w->products[i].quantity, w->products[i].price);
        }
    }
}

int main() {
    warehouse w;
    createWarehouse(&w);

    int choice;
    while (1) {
        printf("\nWarehouse Management System\n");
        printf("1. Add product\n2. Display products\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            product p;
            createProduct(&p);
            addProduct(&w, &p);
            break;
        case 2:
            displayProducts(&w);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}