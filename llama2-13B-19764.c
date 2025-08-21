//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to represent the items to be sorted
struct item {
    int value;
    char name[20];
};

// Define a function to compare two items based on their values
int cmp_value(const void *a, const void *b) {
    const struct item *ia = a;
    const struct item *ib = b;
    if (ia->value < ib->value) {
        return -1;
    } else if (ia->value > ib->value) {
        return 1;
    } else {
        return strcmp(ia->name, ib->name);
    }
}

// Define a function to sort the items based on their values
void sort_values(struct item *items, int count) {
    qsort(items, count, sizeof(struct item), cmp_value);
}

// Define a function to sort the items based on their names
void sort_names(struct item *items, int count) {
    qsort(items, count, sizeof(struct item), (int(*))(&strcmp));
}

int main() {
    // Define an array of items to be sorted
    struct item items[] = {
        { 1, "apple" },
        { 2, "banana" },
        { 3, "cherry" },
        { 4, "date" },
        { 5, "elephant" }
    };

    // Define the number of items to be sorted
    int count = sizeof(items) / sizeof(items[0]);

    // Sort the items based on their values
    sort_values(items, count);

    // Sort the items based on their names
    sort_names(items, count);

    // Print the sorted items
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", items[i].value, items[i].name);
    }

    return 0;
}