//Falcon-180B DATASET v1.0 Category: Data mining ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_ITEMS 1000
#define NUM_CATEGORIES 10
#define NUM_ATTRIBUTES 20
#define MAX_VALUE 1000

typedef struct {
    int id;
    int category;
    int attributes[NUM_ATTRIBUTES];
} Item;

void generate_data(Item items[]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_ITEMS; i++) {
        items[i].id = i;
        items[i].category = rand() % NUM_CATEGORIES;

        for (int j = 0; j < NUM_ATTRIBUTES; j++) {
            items[i].attributes[j] = rand() % MAX_VALUE;
        }
    }
}

void print_item(Item item) {
    printf("ID: %d\n", item.id);
    printf("Category: %d\n", item.category);

    for (int i = 0; i < NUM_ATTRIBUTES; i++) {
        printf("Attribute %d: %d\n", i+1, item.attributes[i]);
    }
}

void find_items_by_category_and_attribute(Item items[], int category, int attribute, int value) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (items[i].category == category && items[i].attributes[attribute-1] == value) {
            print_item(items[i]);
        }
    }
}

int main() {
    Item items[NUM_ITEMS];
    generate_data(items);

    int category, attribute, value;

    printf("Enter category to search: ");
    scanf("%d", &category);

    printf("Enter attribute to search: ");
    scanf("%d", &attribute);

    printf("Enter value to search: ");
    scanf("%d", &value);

    find_items_by_category_and_attribute(items, category, attribute, value);

    return 0;
}