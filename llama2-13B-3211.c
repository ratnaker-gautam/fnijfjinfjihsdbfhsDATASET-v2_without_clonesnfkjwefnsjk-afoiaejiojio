//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10

// Define a struct to represent a person
struct person {
    char name[20];
    int age;
};

// Function to sort an array of structs based on the age field
void sort_by_age(struct person arr[ARRAY_SIZE]) {
    int i, j, min_idx;
    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        for (j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[i].age > arr[j].age) {
                min_idx = i;
                break;
            }
        }
        if (min_idx != i) {
            struct person temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
        }
    }
}

int main() {
    struct person arr[ARRAY_SIZE] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 20},
        {"David", 35},
        {"Eve", 28},
        {"Frank", 38},
        {"Grace", 22},
        {"Henry", 32},
        {"Ivy", 29},
        {"Jim", 36}
    };

    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d. %s %d years old\n", i + 1, arr[i].name, arr[i].age);
    }

    // Sort the array by age
    sort_by_age(arr);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d. %s %d years old\n", i + 1, arr[i].name, arr[i].age);
    }

    return 0;
}