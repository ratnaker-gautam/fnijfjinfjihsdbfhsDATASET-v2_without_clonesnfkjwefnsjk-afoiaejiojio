//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A constant representing the maximum number of items
#define MAX_ITEMS 1000

// Structure to represent an Item with its key and value
typedef struct {
    char key[50];
    int value;
} Item;

// Function declarations
void initializeArray(Item arr[], int *size);
void displayItems(const Item arr[], int size);
int linearSearch(const Item arr[], int size, const char *key);
int binarySearch(const Item arr[], int size, const char *key);
int compareItems(const void *a, const void *b);

int main() {
    Item items[MAX_ITEMS];
    int size = 0;
    char searchKey[50];
    int result;

    // Initialize the array and fill with items
    initializeArray(items, &size);

    // Display the initialized items
    printf("Items in the store:\n");
    displayItems(items, size);

    // Get the key to search from the user
    printf("Enter the key to search for: ");
    scanf("%s", searchKey);

    // Perform a linear search
    result = linearSearch(items, size, searchKey);
    if (result != -1) {
        printf("Linear Search: Found %s with value %d\n", items[result].key, items[result].value);
    } else {
        printf("Linear Search: %s not found.\n", searchKey);
    }

    // Perform a binary search (requires sorting first)
    qsort(items, size, sizeof(Item), compareItems);

    result = binarySearch(items, size, searchKey);
    if (result != -1) {
        printf("Binary Search: Found %s with value %d\n", items[result].key, items[result].value);
    } else {
        printf("Binary Search: %s not found.\n", searchKey);
    }

    return 0;
}

// Function to initialize the array with some items
void initializeArray(Item arr[], int *size) {
    strcpy(arr[*size].key, "apple");
    arr[*size].value = 50;
    (*size)++;

    strcpy(arr[*size].key, "banana");
    arr[*size].value = 20;
    (*size)++;

    strcpy(arr[*size].key, "orange");
    arr[*size].value = 30;
    (*size)++;

    strcpy(arr[*size].key, "mango");
    arr[*size].value = 40;
    (*size)++;

    strcpy(arr[*size].key, "grape");
    arr[*size].value = 80;
    (*size)++;
}

// Function to display the items in the array
void displayItems(const Item arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("Key: %s, Value: %d\n", arr[i].key, arr[i].value);
    }
}

// Function to perform a linear search on the items
int linearSearch(const Item arr[], int size, const char *key) {
    for (int i = 0; i < size; i++) {
        if (strcmp(arr[i].key, key) == 0) {
            return i; // Return the index if found
        }
    }
    return -1; // Return -1 if not found
}

// Function to perform a binary search on the items
int binarySearch(const Item arr[], int size, const char *key) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        int cmp = strcmp(arr[mid].key, key);
        if (cmp == 0) {
            return mid; // Key found
        }
        if (cmp < 0) {
            left = mid + 1; // Search in the right half
        } else {
            right = mid - 1; // Search in the left half
        }
    }
    return -1; // Key not found
}

// Comparison function for qsort
int compareItems(const void *a, const void *b) {
    const Item *itemA = (const Item *)a;
    const Item *itemB = (const Item *)b;
    return strcmp(itemA->key, itemB->key);
}