//Falcon-180B DATASET v1.0 Category: Data mining ; Style: invasive
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_ITEMS 100000
#define MAX_CATEGORIES 100

typedef struct {
    char *name;
    int count;
} category_t;

typedef struct {
    char *name;
    float price;
    int category;
} item_t;

category_t categories[MAX_CATEGORIES];
item_t items[MAX_ITEMS];

int num_categories = 0;
int num_items = 0;

void init() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CATEGORIES; i++) {
        categories[i].name = malloc(16 * sizeof(char));
        sprintf(categories[i].name, "Category %d", i + 1);
        categories[i].count = 0;
    }

    num_categories = 0;

    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name = malloc(32 * sizeof(char));
        sprintf(items[i].name, "Item %d", i + 1);
        items[i].price = rand() % 100 + 1;
        items[i].category = rand() % num_categories + 1;

        if (items[i].category == num_categories) {
            categories[num_categories - 1].count++;
            num_categories++;
        }
    }

    num_items = 0;

    for (int i = 0; i < num_categories; i++) {
        num_items += categories[i].count;
    }
}

void print_categories() {
    for (int i = 0; i < num_categories; i++) {
        printf("%s: %d items\n", categories[i].name, categories[i].count);
    }
}

void print_items(int category) {
    int count = 0;

    for (int i = 0; i < num_items; i++) {
        if (items[i].category == category) {
            printf("%s - $%.2f\n", items[i].name, items[i].price);
            count++;

            if (count == 10) {
                break;
            }
        }
    }
}

int main() {
    init();

    printf("Categories:\n");
    print_categories();

    int category;
    scanf("%d", &category);

    printf("Items in category %d:\n", category);
    print_items(category);

    return 0;
}