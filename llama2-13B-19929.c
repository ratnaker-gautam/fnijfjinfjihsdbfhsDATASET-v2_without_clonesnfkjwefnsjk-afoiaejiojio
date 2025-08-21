//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 100

// Define a struct to hold the data
struct data {
    int value;
    char name[20];
};

// Function to generate random data
void generate_data(struct data arr[ARRAY_SIZE]) {
    int i, j;
    for (i = 0; i < ARRAY_SIZE; i++) {
        // Generate a random integer and string
        arr[i].value = (int)((double)i * 1000 + (double)rand() / RAND_MAX);
        for (j = 0; j < 20; j++) {
            arr[i].name[j] = (char)('a' + (int)(j * 1000 + (double)rand() / RAND_MAX) % 26);
        }
    }
}

// Function to sort the data
void sort_data(struct data arr[ARRAY_SIZE]) {
    int i, j, k;
    for (i = 0; i < ARRAY_SIZE; i++) {
        for (j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[i].value < arr[j].value) {
                // Swap the elements
                struct data temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

int main() {
    struct data arr[ARRAY_SIZE];
    generate_data(arr);
    sort_data(arr);
    // Print the sorted array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d - %s\n", arr[i].value, arr[i].name);
    }
    return 0;
}