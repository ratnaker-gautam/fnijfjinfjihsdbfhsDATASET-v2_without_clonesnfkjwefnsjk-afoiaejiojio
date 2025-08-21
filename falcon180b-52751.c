//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 1000

// Define a structure for each element in the array
typedef struct {
    int data;
    bool isMarked;
} Element;

// Create an array of elements
Element arr[MAX_SIZE];

// Initialize the array with random values
void initArray() {
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = rand() % 1000;
        arr[i].isMarked = false;
    }
}

// Search for an element in the array using linear search
int linearSearch(int key) {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (arr[i].data == key &&!arr[i].isMarked) {
            arr[i].isMarked = true;
            return i;
        }
    }
    return -1;
}

// Search for an element in the array using binary search
int binarySearch(int key) {
    int left = 0;
    int right = MAX_SIZE - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (arr[mid].data == key &&!arr[mid].isMarked) {
            arr[mid].isMarked = true;
            return mid;
        } else if (arr[mid].data < key) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

// Main function to test the search algorithms
int main() {
    initArray();

    int key = rand() % 1000;
    printf("Searching for key %d...\n", key);

    int result1 = linearSearch(key);
    if (result1!= -1) {
        printf("Found key %d at position %d using linear search.\n", key, result1);
    } else {
        printf("Key %d not found using linear search.\n", key);
    }

    int result2 = binarySearch(key);
    if (result2!= -1) {
        printf("Found key %d at position %d using binary search.\n", key, result2);
    } else {
        printf("Key %d not found using binary search.\n", key);
    }

    return 0;
}