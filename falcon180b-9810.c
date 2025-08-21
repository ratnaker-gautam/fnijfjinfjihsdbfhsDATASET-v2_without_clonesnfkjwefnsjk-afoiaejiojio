//Falcon-180B DATASET v1.0 Category: Data mining ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 10
#define MAX_CATEGORY_LENGTH 50

typedef struct {
    char name[MAX_CATEGORY_LENGTH];
    int count;
} category;

category categories[MAX_CATEGORIES];
int num_categories = 0;

void add_category(char* name) {
    category* new_category = &categories[num_categories];
    strcpy(new_category->name, name);
    new_category->count = 0;
    num_categories++;
}

void add_item(char* category_name, char* item_name) {
    int category_index = -1;
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            category_index = i;
            break;
        }
    }
    if (category_index == -1) {
        add_category(category_name);
        category_index = num_categories - 1;
    }
    categories[category_index].count++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: %d items\n", categories[i].name, categories[i].count);
    }
}

int main() {
    srand(time(NULL));
    add_category("Electronics");
    add_category("Clothing");
    add_category("Books");
    add_item("Electronics", "Laptop");
    add_item("Electronics", "Phone");
    add_item("Clothing", "Shirt");
    add_item("Clothing", "Pants");
    add_item("Books", "Fiction");
    add_item("Books", "Non-fiction");
    print_categories();
    return 0;
}