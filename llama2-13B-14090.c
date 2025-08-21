//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_SIZE 10

// Define the dragon lairs array
int dragonLairs[ARRAY_SIZE][2] = {
    {10, 20},
    {30, 40},
    {50, 60},
    {70, 80},
    {90, 100}
};

// Define the knight array
int knightArray[ARRAY_SIZE];

// Function to swap two elements in the dragon lairs array
void swapDragonLairs(int *lair1, int *lair2) {
    int temp = *lair1;
    *lair1 = *lair2;
    *lair2 = temp;
}

// Function to sort the dragon lairs array in ascending order
void sortDragonLairs() {
    int i, j, min;
    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        min = i;
        for (j = i + 1; j < ARRAY_SIZE; j++) {
            if (dragonLairs[j][0] < dragonLairs[min][0]) {
                min = j;
            }
        }
        swapDragonLairs(&dragonLairs[min][0], &dragonLairs[i][0]);
    }
}

// Function to print the sorted dragon lairs array
void printDragonLairs() {
    int i;
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d, %d\n", dragonLairs[i][0], dragonLairs[i][1]);
    }
}

// Main function
int main() {
    // Initialize the knight array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        knightArray[i] = i + 1;
    }

    // Sort the dragon lairs array
    sortDragonLairs();

    // Print the sorted dragon lairs array
    printDragonLairs();

    return 0;
}