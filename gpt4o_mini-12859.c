//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_SIZE 100

typedef struct {
    int id;
    char name[50];
    float value; 
} Item;

void insertItems(Item items[], int *count) {
    for (int i = 0; i < DATA_SIZE; i++) {
        items[i].id = i + 1;
        snprintf(items[i].name, sizeof(items[i].name), "Item%d", i + 1);
        items[i].value = (float)(rand() % 1000) / 10.0;
    }
    *count = DATA_SIZE;
}

void displayItems(const Item items[], int count) {
    printf("\n--- Items ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d, Name: %s, Value: %.2f\n", items[i].id, items[i].name, items[i].value);
    }
}

int linearSearch(const Item items[], int count, int targetId) {
    for (int i = 0; i < count; i++) {
        if (items[i].id == targetId) {
            return i; // item found
        }
    }
    return -1; // item not found
}

int binarySearch(const Item items[], int count, int targetId) {
    int left = 0;
    int right = count - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (items[mid].id == targetId) {
            return mid; // item found
        }
        if (items[mid].id < targetId) {
            left = mid + 1; // search in the right half
        } else {
            right = mid - 1; // search in the left half
        }
    }
    return -1; // item not found
}

void sortItems(Item items[], int count) {
    // Simple Bubble Sort for demonstration purposes
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (items[j].id > items[j + 1].id) {
                Item temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

int main() {
    Item items[DATA_SIZE];
    int count = 0;

    // Seed the random number generator
    srand(time(NULL));
    
    // Insert items
    insertItems(items, &count);
    displayItems(items, count);
    
    // Sort items for binary search
    sortItems(items, count);
    
    // Prompt for search
    int targetId;
    printf("\nEnter the ID of the item to search (1 to %d): ", DATA_SIZE);
    scanf("%d", &targetId);

    // Linear Search
    printf("\n--- Linear Search ---\n");
    int linearResult = linearSearch(items, count, targetId);
    if (linearResult != -1) {
        printf("Item found: ID: %d, Name: %s, Value: %.2f\n", 
               items[linearResult].id, items[linearResult].name, items[linearResult].value);
    } else {
        printf("Item with ID %d not found using Linear Search.\n", targetId);
    }

    // Binary Search
    printf("\n--- Binary Search ---\n");
    int binaryResult = binarySearch(items, count, targetId);
    if (binaryResult != -1) {
        printf("Item found: ID: %d, Name: %s, Value: %.2f\n", 
               items[binaryResult].id, items[binaryResult].name, items[binaryResult].value);
    } else {
        printf("Item with ID %d not found using Binary Search.\n", targetId);
    }

    return 0;
}