//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: accurate
#include <stdio.h>
#define MAX_PRODUCTS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int stock_level;
    int max_stock_level;
} Product;

Product warehouse[MAX_PRODUCTS];

void init_warehouse() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(warehouse[i].name, "Empty");
        warehouse[i].stock_level = 0;
        warehouse[i].max_stock_level = 0;
    }
}

void add_product(const char *name, int initial_stock, int max_stock) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse[i].stock_level == 0 && warehouse[i].max_stock_level == 0) {
            strcpy(warehouse[i].name, name);
            warehouse[i].stock_level = initial_stock;
            warehouse[i].max_stock_level = max_stock;
            break;
        }
    }
}

void remove_product(const char *name) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            warehouse[i].stock_level = 0;
            warehouse[i].max_stock_level = 0;
            strcpy(warehouse[i].name, "Empty");
            break;
        }
    }
}

void display_stock() {
    printf("Current stock levels:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(warehouse[i].name, "Empty") != 0) {
            printf("%s: %d\n", warehouse[i].name, warehouse[i].stock_level);
        }
    }
}

int main() {
    init_warehouse();

    char command[10];
    char product_name[MAX_NAME_LENGTH];
    int product_stock, product_max_stock;

    while (1) {
        printf("Enter command (add|remove|display|quit): ");
        scanf("%s", command);

        if (strcmp(command, "quit") == 0) {
            break;
        }

        if (strcmp(command, "add") == 0) {
            printf("Enter product name: ");
            scanf("%s", product_name);
            printf("Enter initial stock level: ");
            scanf("%d", &product_stock);
            printf("Enter maximum stock level: ");
            scanf("%d", &product_max_stock);
            add_product(product_name, product_stock, product_max_stock);
        } else if (strcmp(command, "remove") == 0) {
            printf("Enter product name: ");
            scanf("%s", product_name);
            remove_product(product_name);
        } else if (strcmp(command, "display") == 0) {
            display_stock();
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}