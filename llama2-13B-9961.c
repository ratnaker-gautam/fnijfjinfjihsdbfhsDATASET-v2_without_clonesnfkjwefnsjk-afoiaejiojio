//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100
#define SEARCH_RADIUS 5

// Structure to store the data
typedef struct {
    int value;
    int index;
} data_t;

// Function to generate random data
void generate_data(data_t *array, int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        array[i].value = rand() % 100;
        array[i].index = i;
    }
}

// Function to search for a specific value
int search(data_t *array, int size, int value) {
    int i, j;
    for (i = 0; i < size; i++) {
        if (array[i].value == value) {
            return array[i].index;
        }
        if (abs(array[i].value - value) < SEARCH_RADIUS) {
            // Check surrounding elements
            for (j = i - SEARCH_RADIUS; j <= i + SEARCH_RADIUS; j++) {
                if (abs(array[j].value - value) < SEARCH_RADIUS) {
                    return j;
                }
            }
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    data_t array[MAX_ARRAY_SIZE];
    generate_data(array, MAX_ARRAY_SIZE);

    int found = search(array, MAX_ARRAY_SIZE, 50);
    if (found != -1) {
        printf("Value %d found at index %d\n", 50, found);
    } else {
        printf("Value %d not found\n", 50);
    }

    return 0;
}