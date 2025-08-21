//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define SORT_MAX 100

// Define a struct to represent our sortable items
struct sort_item {
    int id;
    char name[20];
};

// Define a function to compare two sort items
int compare_items(const void *a, const void *b) {
    struct sort_item *item_a = a;
    struct sort_item *item_b = b;

    if (strcmp(item_a->name, item_b->name) < 0) {
        return -1;
    } else if (strcmp(item_a->name, item_b->name) > 0) {
        return 1;
    } else {
        return 0;
    }
}

// Define a function to sort the list of sort items
void sort_list(struct sort_item *list, int num_items) {
    qsort(list, num_items, sizeof(struct sort_item), compare_items);
}

int main() {
    // Create an array of sort items
    struct sort_item items[SORT_MAX] = {
        { 1, "apple" },
        { 2, "banana" },
        { 3, "cherry" },
        { 4, "orange" },
        { 5, "pear" },
        { 6, "grape" },
        { 7, "kiwi" },
        { 8, "mango" },
        { 9, "pineapple" },
        { 10, "watermelon" }
    };

    // Sort the list of sort items
    sort_list(items, sizeof(items) / sizeof(items[0]));

    // Print the sorted list
    for (int i = 0; i < sizeof(items) / sizeof(items[0]); i++) {
        printf("%d - %s\n", items[i].id, items[i].name);
    }

    return 0;
}