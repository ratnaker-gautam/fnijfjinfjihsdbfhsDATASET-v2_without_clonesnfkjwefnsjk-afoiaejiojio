//Code Llama-13B DATASET v1.0 Category: Searching algorithm ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct {
    int key;
    char value[10];
} item_t;

int binary_search(item_t items[], int size, int key) {
    int low = 0, high = size - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (items[mid].key == key) {
            return mid;
        }
        if (items[mid].key < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main() {
    item_t items[MAX_ITEMS] = {
        {1, "apple"},
        {2, "banana"},
        {3, "cherry"},
        {4, "date"},
        {5, "elderberry"},
        {6, "fig"},
        {7, "grape"},
        {8, "kiwi"},
        {9, "lemon"},
        {10, "mango"}
    };

    int size = sizeof(items) / sizeof(item_t);
    int key = 5;

    int index = binary_search(items, size, key);
    if (index != -1) {
        printf("Item with key %d found at index %d: %s\n", key, index, items[index].value);
    } else {
        printf("Item with key %d not found\n", key);
    }

    return 0;
}