//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 100
#define MAX_CATEGORIES 10

struct item {
    char name[50];
    char category[20];
    int quantity;
    float price;
};

struct customer {
    char name[50];
    int customer_id;
};

struct category {
    char name[20];
    int category_id;
};

struct item items[MAX_ITEMS];
struct customer customers[MAX_CUSTOMERS];
struct category categories[MAX_CATEGORIES];

int num_items = 0, num_customers = 0, num_categories = 0;

void add_item(char *name, char *category, int quantity, float price) {
    strcpy(items[num_items].name, name);
    strcpy(items[num_items].category, category);
    items[num_items].quantity = quantity;
    items[num_items].price = price;
    num_items++;
}

void add_customer(char *name, int customer_id) {
    strcpy(customers[num_customers].name, name);
    customers[num_customers].customer_id = customer_id;
    num_customers++;
}

void add_category(char *name, int category_id) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].category_id = category_id;
    num_categories++;
}

void display_items() {
    printf("Item Name\tCategory\tQuantity\tPrice\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%s\t%d\t%.2f\n", items[i].name, items[i].category, items[i].quantity, items[i].price);
    }
}

void display_customers() {
    printf("Customer Name\tCustomer ID\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%s\t%d\n", customers[i].name, customers[i].customer_id);
    }
}

void display_categories() {
    printf("Category Name\tCategory ID\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\t%d\n", categories[i].name, categories[i].category_id);
    }
}

int main() {
    // Add items
    add_item("Aspirin", "Pain Relief", 100, 0.50);
    add_item("Paracetamol", "Pain Relief", 50, 0.75);
    add_item("Ibuprofen", "Pain Relief", 25, 1.00);
    add_item("Bandages", "First Aid", 100, 1.50);
    add_item("Antiseptic Cream", "First Aid", 50, 2.00);

    // Add customers
    add_customer("John Doe", 1);
    add_customer("Jane Smith", 2);

    // Add categories
    add_category("Pain Relief", 1);
    add_category("First Aid", 2);

    display_items();
    display_customers();
    display_categories();

    return 0;
}