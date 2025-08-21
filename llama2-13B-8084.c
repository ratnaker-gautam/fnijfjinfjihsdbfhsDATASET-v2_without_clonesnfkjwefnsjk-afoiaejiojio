//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SORRY_NOT_SORRY 0

// Define a struct to hold our data
struct thing {
    int x;
    char name[20];
};

// Function to generate a random array of structs
void generate_array(struct thing arr[10]) {
    int i;
    for (i = 0; i < 10; i++) {
        arr[i].x = rand() % 100;
        sprintf(arr[i].name, "Thingy %d", i);
    }
}

// Function to sort the array of structs
void sort_array(struct thing arr[10]) {
    int i, j, swap;

    // Shuffle the array to mix things up a bit
    for (i = 0; i < 10; i++) {
        swap = rand() % 10;
        struct thing temp = arr[i];
        arr[i] = arr[swap];
        arr[swap] = temp;
    }

    // Sort the array using the "insertion sort" method
    for (i = 1; i < 10; i++) {
        for (j = i - 1; j >= 0; j--) {
            if (arr[j].x < arr[j + 1].x) {
                swap = arr[j].x;
                arr[j].x = arr[j + 1].x;
                arr[j + 1].x = swap;
            }
        }
    }
}

int main() {
    struct thing arr[10];
    generate_array(arr);
    sort_array(arr);

    // Print the sorted array
    for (int i = 0; i < 10; i++) {
        printf("%d - %s\n", arr[i].x, arr[i].name);
    }

    return SORRY_NOT_SORRY;
}