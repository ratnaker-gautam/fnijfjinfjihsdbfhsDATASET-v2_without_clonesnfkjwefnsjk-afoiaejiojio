//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 100

typedef struct {
    int id;
    char name[50];
    int quantity;
    int category_id;
} Item;

typedef struct {
    int id;
    char name[50];
} Category;

Item items[MAX_ITEMS];
Category categories[MAX_CATEGORIES];
int num_items = 0;
int num_categories = 0;

void generateRandomItem() {
    Item new_item;
    new_item.id = rand() % MAX_ITEMS;
    new_item.name[0] = 'A' + rand() % 26;
    new_item.quantity = rand() % 100;
    new_item.category_id = rand() % MAX_CATEGORIES;
    items[new_item.id] = new_item;
    num_items++;
}

void generateRandomCategory() {
    Category new_category;
    new_category.id = rand() % MAX_CATEGORIES;
    new_category.name[0] = 'A' + rand() % 26;
    categories[new_category.id] = new_category;
    num_categories++;
}

void printItems() {
    printf("ITEMS:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s (%d) - %s\n", i+1, items[i].name, items[i].quantity, categories[items[i].category_id].name);
    }
}

void printCategories() {
    printf("CATEGORIES:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%d. %s\n", i+1, categories[i].name);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        generateRandomCategory();
    }
    for (int i = 0; i < 50; i++) {
        generateRandomItem();
    }
    printCategories();
    printItems();
    return 0;
}