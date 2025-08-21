//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10000
#define MAX_CATEGORIES 100
#define MAX_ITEMS_PER_CATEGORY 1000

typedef struct {
    char name[50];
    int count;
} category_t;

typedef struct {
    char name[50];
    int category_id;
} item_t;

int main() {
    int num_categories, num_items, i, j, k, category_id;
    category_t categories[MAX_CATEGORIES];
    item_t items[MAX_ITEMS];

    printf("Enter number of categories: ");
    scanf("%d", &num_categories);

    printf("Enter categories:\n");
    for (i = 0; i < num_categories; i++) {
        scanf("%s", categories[i].name);
        categories[i].count = 0;
    }

    printf("Enter number of items: ");
    scanf("%d", &num_items);

    printf("Enter items:\n");
    for (i = 0; i < num_items; i++) {
        scanf("%s", items[i].name);
        printf("Enter category for %s: ", items[i].name);
        scanf("%d", &items[i].category_id);
        categories[items[i].category_id - 1].count++;
    }

    printf("Category\tCount\n");
    for (i = 0; i < num_categories; i++) {
        printf("%s\t%d\n", categories[i].name, categories[i].count);
    }

    printf("\nItem\tCategory\n");
    for (i = 0; i < num_items; i++) {
        printf("%s\t%d\n", items[i].name, items[i].category_id);
    }

    return 0;
}