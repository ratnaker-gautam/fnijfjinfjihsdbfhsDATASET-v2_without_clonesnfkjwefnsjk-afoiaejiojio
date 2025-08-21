//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10

int main() {
    int arr[ARRAY_SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int i, j, temp;
    char str[20];

    sprintf(str, "Welcome to the Arithmetic Party!");
    printf("%s\n", str);

    // Arithmetic Operations
    for (i = 0; i < ARRAY_SIZE; i++) {
        for (j = 0; j < ARRAY_SIZE; j++) {
            if (i != j) {
                temp = arr[i] + arr[j];
                arr[i] = temp;
            }
        }
    }

    // Print the Results
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Randomize the Array
    for (i = 0; i < ARRAY_SIZE; i++) {
        temp = rand() % 10;
        arr[i] = temp;
    }

    // Shuffle the Array
    for (i = 0; i < ARRAY_SIZE; i++) {
        temp = arr[i];
        j = i + rand() % (ARRAY_SIZE - i);
        arr[i] = arr[j];
        arr[j] = temp;
    }

    // Sort the Array
    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        int min_idx = i;
        for (j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
        }
    }

    // Print the Results
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}