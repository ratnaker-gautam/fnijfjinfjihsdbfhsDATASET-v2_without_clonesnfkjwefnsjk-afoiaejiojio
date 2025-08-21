//Falcon-180B DATASET v1.0 Category: Data mining ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 10
#define MAX_CATEGORY_NAME_LEN 50

typedef struct {
    char name[MAX_CATEGORY_NAME_LEN];
    int count;
} category_t;

typedef struct {
    int category_index;
    int count;
} item_t;

category_t categories[MAX_CATEGORIES];
int num_categories;

item_t items[MAX_ITEMS];
int num_items;

void initialize() {
    num_categories = 0;
    num_items = 0;
}

void add_category(const char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }

    strncpy(categories[num_categories].name, name, MAX_CATEGORY_NAME_LEN);
    categories[num_categories].count = 0;

    num_categories++;
}

void add_item(int category_index) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Too many items.\n");
        return;
    }

    items[num_items].category_index = category_index;
    items[num_items].count = 1;

    num_items++;
}

void display_categories() {
    printf("Categories:\n");

    for (int i = 0; i < num_categories; i++) {
        printf("%s: %d\n", categories[i].name, categories[i].count);
    }
}

void display_items() {
    printf("Items:\n");

    for (int i = 0; i < num_items; i++) {
        printf("%d: %s (%d)\n", i+1, categories[items[i].category_index].name, items[i].count);
    }
}

int main() {
    initialize();

    add_category("Electronics");
    add_category("Clothing");
    add_category("Books");

    add_item(0);
    add_item(0);
    add_item(1);
    add_item(1);
    add_item(2);

    display_categories();
    display_items();

    return 0;
}