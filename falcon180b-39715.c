//Falcon-180B DATASET v1.0 Category: Sorting ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of elements that can be sorted
#define MAX_ELEMENTS 100

// Define the size of each element
#define ELEMENT_SIZE 10

// Define the structure of each element
typedef struct {
    char name[ELEMENT_SIZE];
    int age;
} element;

// Function to compare two elements
int compare(const void *a, const void *b) {
    element *e1 = (element *)a;
    element *e2 = (element *)b;
    
    // Compare the age of the two elements
    if (e1->age < e2->age) {
        return -1;
    } else if (e1->age > e2->age) {
        return 1;
    } else {
        return 0;
    }
}

// Function to sort an array of elements
void sort(element *arr, int n) {
    qsort(arr, n, sizeof(element), compare);
}

// Function to print an array of elements
void print(element *arr, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%s %d\n", arr[i].name, arr[i].age);
    }
}

// Main function
int main() {
    element arr[MAX_ELEMENTS];
    int n;
    
    // Populate the array with random elements
    for (n = 0; n < MAX_ELEMENTS; n++) {
        sprintf(arr[n].name, "Name %d", n);
        arr[n].age = rand() % 100;
    }
    
    // Sort the array
    sort(arr, MAX_ELEMENTS);
    
    // Print the sorted array
    printf("Sorted array:\n");
    print(arr, MAX_ELEMENTS);
    
    return 0;
}