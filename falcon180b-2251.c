//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    char name[50];
    int num_items;
} Category;

Item items[MAX_ITEMS];
Category categories[MAX_CATEGORIES];

int num_items = 0;
int num_categories = 0;

void add_item(char* name, int quantity, float price) {
    strcpy(items[num_items].name, name);
    items[num_items].quantity = quantity;
    items[num_items].price = price;
    num_items++;
}

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    num_categories++;
}

void print_items() {
    printf("Item Name\tQuantity\tPrice\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%d\t%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void print_categories() {
    printf("Category Name\tNumber of Items\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\t%d\n", categories[i].name, categories[i].num_items);
    }
}

int main() {
    add_category("Medicine");
    add_category("First Aid");
    add_category("Vitamins");

    add_item("Paracetamol", 50, 2.50);
    add_item("Ibuprofen", 30, 3.00);
    add_item("Aspirin", 100, 1.50);

    add_item("Bandage", 20, 0.50);
    add_item("Gauze", 10, 1.00);
    add_item("Antiseptic", 5, 3.00);

    add_item("Vitamin C", 40, 1.00);
    add_item("Vitamin D", 20, 2.00);
    add_item("Multivitamin", 15, 3.50);

    print_items();
    print_categories();

    return 0;
}