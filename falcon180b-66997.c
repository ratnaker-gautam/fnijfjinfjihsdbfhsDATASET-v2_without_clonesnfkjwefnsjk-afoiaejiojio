//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int count;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    Item items[MAX_ITEMS];
} Category;

Category categories[MAX_CATEGORIES];
int num_categories = 0;

void add_category(char* name) {
    categories[num_categories].name[0] = '\0';
    strcat(categories[num_categories].name, name);
    num_categories++;
}

void add_item(char* name, int category_index) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, "") == 0) {
            add_category("");
        }
    }
    Item item;
    strcpy(item.name, name);
    item.count = 1;
    categories[category_index].items[categories[category_index].num_items++] = item;
}

void print_items(int category_index) {
    printf("Category: %s\n", categories[category_index].name);
    for (int i = 0; i < categories[category_index].num_items; i++) {
        printf("%s: %d\n", categories[category_index].items[i].name, categories[category_index].items[i].count);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%d. %s\n", i+1, categories[i].name);
    }
}

int main() {
    add_category("Food");
    add_category("Clothing");
    add_item("Milk", 0);
    add_item("Bread", 0);
    add_item("T-shirt", 1);
    add_item("Jeans", 1);
    print_categories();
    int choice;
    printf("Enter category number: ");
    scanf("%d", &choice);
    print_items(choice-1);
    return 0;
}