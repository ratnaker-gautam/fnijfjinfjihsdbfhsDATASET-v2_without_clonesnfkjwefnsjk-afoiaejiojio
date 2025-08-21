//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Define a struct to represent our peaceful creatures
struct creature {
    char name[MAX_LENGTH];
    int age;
};

// Define a function to sort the creatures in a peaceful way
void sort_creatures(struct creature arr[], int len) {
    int i, j, k;
    for (i = 0; i < len - 1; i++) {
        for (j = i + 1; j < len; j++) {
            if (strcmp(arr[i].name, arr[j].name) > 0) {
                // Exchange the positions of the two creatures
                struct creature temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

int main() {
    // Define an array of struct creature
    struct creature arr[5] = {
        {"Frodo", 50},
        {"Gandalf", 1500},
        {"Sam", 55},
        {"Merry", 45},
        {"Pippin", 40}
    };

    // Print the unsorted array
    printf("Unsorted array:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s %d\n", arr[i].name, arr[i].age);
    }

    // Sort the array using the sort_creatures function
    sort_creatures(arr, 5);

    // Print the sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s %d\n", arr[i].name, arr[i].age);
    }

    return 0;
}