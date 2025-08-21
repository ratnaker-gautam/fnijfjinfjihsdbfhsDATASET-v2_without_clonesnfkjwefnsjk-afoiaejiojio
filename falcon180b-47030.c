//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CATEGORIES 10
#define MAX_CATEGORY_LEN 20

typedef struct {
    char name[MAX_CATEGORY_LEN];
    int count;
} Category;

typedef struct {
    char name[MAX_CATEGORY_LEN];
    int category;
} Item;

void generate_random_data(Item items[], int num_items, Category categories[], int num_categories) {
    srand(time(NULL));

    for (int i = 0; i < num_items; i++) {
        strcpy(items[i].name, "Item ");
        int rand_num = rand() % num_categories;
        items[i].category = rand_num;
    }

    for (int i = 0; i < num_categories; i++) {
        strcpy(categories[i].name, "Category ");
        categories[i].count = 0;
    }
}

void print_categories(Category categories[], int num_categories) {
    for (int i = 0; i < num_categories; i++) {
        printf("%s: %d\n", categories[i].name, categories[i].count);
    }
}

int main() {
    Item items[MAX_ITEMS];
    Category categories[MAX_CATEGORIES];

    int num_items = rand() % MAX_ITEMS + 1;
    int num_categories = rand() % MAX_CATEGORIES + 1;

    generate_random_data(items, num_items, categories, num_categories);

    printf("Item categories:\n");
    print_categories(categories, num_categories);

    return 0;
}