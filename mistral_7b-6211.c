//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int stock;
    float price;
} Item;

Item inventory[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, int qty, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Inventory is full.\n");
        return;
    }
    strcpy(inventory[num_items].name, name);
    inventory[num_items].stock = qty;
    inventory[num_items].price = price;
    num_items++;
}

void remove_item(char *name) {
    for (int i = 0; i < num_items; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            for (int j = i; j < num_items - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            num_items--;
            printf("Item %s removed.\n", name);
            return;
        }
    }
    printf("Item %s not found.\n", name);
}

void update_stock(char *name, int qty) {
    for (int i = 0; i < num_items; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].stock += qty;
            printf("Stock of %s updated.\n", name);
            return;
        }
    }
    printf("Item %s not found.\n", name);
}

void display_inventory() {
    printf("--------STOCK INVENTORY--------\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s : %d : %.2f\n", inventory[i].name, inventory[i].stock, inventory[i].price);
    }
}

void sales_report(float start_date, float end_date) {
    float total_sales = 0.0;
    printf("--------SALES REPORT--------\n");
    for (int i = 0; i < num_items; i++) {
        int sold = 0;
        for (int j = 0; j < 30; j++) { // Assuming monthly sales report
            Item sale;
            FILE *file = fopen(inventory[i].name, "r");
            if (file == NULL) {
                printf("%s sales report not found.\n", inventory[i].name);
                continue;
            }
            fscanf(file, "%s%d%f", sale.name, &sale.stock, &sale.price);
            fclose(file);
            if (start_date <= sale.stock && sale.stock <= end_date) {
                sold += sale.stock;
                total_sales += sold * inventory[i].price;
                printf("%s : %d : %.2f : %.2f\n", sale.name, sale.stock, sale.price, sold * inventory[i].price);
            }
        }
        printf("%s : %.2f\n", inventory[i].name, total_sales);
        total_sales = 0.0;
    }
}

int main() {
    add_item("Paracetamol", 50, 5.0);
    add_item("Ibuprofen", 30, 7.5);
    add_item("Aspirin", 20, 3.5);

    display_inventory();

    remove_item("Ibuprofen");

    update_stock("Paracetamol", 10);

    display_inventory();

    sales_report(0.0, 30.0);

    return 0;
}