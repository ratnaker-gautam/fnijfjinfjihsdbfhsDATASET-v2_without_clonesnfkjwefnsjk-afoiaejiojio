//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Define the bubble tea beverage structure
typedef struct {
    int num;
    char flavor[20];
} BubbleTea;

// Function to print the array elements
void printArray(BubbleTea arr[]) {
    int i;
    for(i = 0; i < MAX_SIZE; i++) {
        printf("Element %d: Number %d, Flavor %s\n", i, arr[i].num, arr[i].flavor);
    }
}

// Function to swap two elements
void swap(BubbleTea *a, BubbleTea *b) {
    BubbleTea temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array using Bubble Tea Sort algorithm
void bubbleTeaSort(BubbleTea arr[]) {
    int i, j, flag;
    for(i = 0; i < MAX_SIZE - 1; i++) {
        flag = 0;
        for(j = 0; j < MAX_SIZE - i - 1; j++) {
            if(arr[j].num > arr[j+1].num) {
                // Swap the elements
                swap(&arr[j], &arr[j+1]);

                // Add some bubble tea to the mix
                printf("Swapped elements %d and %d\n", j, j+1);
                printf("Adding a delicious %s bubble tea to the mix...\n", arr[j].flavor);

                // Update the flag
                flag = 1;
            }
        }

        // If no swap was made in the inner loop, then the array is already sorted
        if(flag == 0) {
            break;
        }
    }
}

// Main function
int main() {
    // Initialize the array with some random numbers and flavors
    BubbleTea arr[MAX_SIZE] = {
        {1, "Mango"},
        {5, "Strawberry"},
        {3, "Peach"},
        {4, "Pineapple"},
        {2, "Blueberry"},
        {10, "Watermelon"},
        {7, "Grapefruit"},
        {8, "Lemon"},
        {6, "Orange"},
        {9, "Kiwi"}
    };

    // Print the initial array
    printf("Initial Array:\n");
    printArray(arr);

    // Sort the array using Bubble Tea Sort algorithm
    bubbleTeaSort(arr);

    // Print the sorted array
    printf("\nSorted Array:\n");
    printArray(arr);

    return 0;
}