//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000
#define MAX_STRING_LENGTH 100

typedef struct {
    char name[MAX_STRING_LENGTH];
    int id;
} Element;

void initialize_array(Element arr[], int size) {
    for (int i = 0; i < size; i++) {
        snprintf(arr[i].name, MAX_STRING_LENGTH, "Element%d", i + 1);
        arr[i].id = i + 1;
    }
}

int linear_search(Element arr[], int size, int target_id) {
    for (int i = 0; i < size; i++) {
        if (arr[i].id == target_id) {
            return i;
        }
    }
    return -1;
}

int binary_search(Element arr[], int size, int target_id) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid].id == target_id) {
            return mid;
        }

        if (arr[mid].id < target_id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

int compare(const void *a, const void *b) {
    return ((Element *)a)->id - ((Element *)b)->id;
}

void display_element(Element el) {
    printf("Found Element: Name = %s, ID = %d\n", el.name, el.id);
}

void search_elements() {
    Element arr[MAX_ELEMENTS];
    int size = MAX_ELEMENTS;

    // Initialize elements
    initialize_array(arr, size);

    // Randomly shuffle the array for search
    qsort(arr, size, sizeof(Element), compare);
    
    int target_id;
    printf("Enter the ID to search for (1 to %d): ", size);
    scanf("%d", &target_id);

    // Linear Search
    int lin_res = linear_search(arr, size, target_id);
    if (lin_res != -1) {
        display_element(arr[lin_res]);
    } else {
        printf("Element with ID %d not found using Linear Search.\n", target_id);
    }

    // Binary Search
    int bin_res = binary_search(arr, size, target_id);
    if (bin_res != -1) {
        display_element(arr[bin_res]);
    } else {
        printf("Element with ID %d not found using Binary Search.\n", target_id);
    }
}

int main() {
    printf("Welcome to the Future-Proof Searching Algorithm Program!\n");
    search_elements();
    
    return 0;
}