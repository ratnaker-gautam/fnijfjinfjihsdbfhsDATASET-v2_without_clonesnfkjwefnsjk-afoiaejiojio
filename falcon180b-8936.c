//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 100

typedef struct {
    char name[50];
    int code;
    float price;
    int quantity;
} item;

typedef struct {
    char name[50];
    int code;
} category;

category categories[MAX_CATEGORIES];
item items[MAX_ITEMS];
int num_categories, num_items;

void add_category(char *name, int code) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].code = code;
    num_categories++;
}

void add_item(char *name, int code, float price, int quantity) {
    strcpy(items[num_items].name, name);
    items[num_items].code = code;
    items[num_items].price = price;
    items[num_items].quantity = quantity;
    num_items++;
}

void display_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("Name: %s, Code: %d\n", categories[i].name, categories[i].code);
    }
}

void display_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("Name: %s, Code: %d, Price: %f, Quantity: %d\n", items[i].name, items[i].code, items[i].price, items[i].quantity);
    }
}

int main() {
    add_category("Medicine", 1);
    add_category("First Aid", 2);
    add_category("Supplements", 3);

    add_item("Paracetamol", 1, 10.50, 50);
    add_item("Ibuprofen", 1, 12.75, 30);
    add_item("Bandages", 2, 5.25, 100);
    add_item("Vitamin C", 3, 7.99, 60);

    display_categories();
    display_items();

    return 0;
}