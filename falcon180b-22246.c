//Falcon-180B DATASET v1.0 Category: Recursive ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_TRIES 10

int arr[MAX_SIZE];

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random array of integers
void rand_array(int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand_int(1, MAX_SIZE);
    }
}

// Function to print an array
void print_array(int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to recursively sort an array in ascending order
void sort_array(int size) {
    if (size <= 1) {
        return;
    }

    int tries = 0;
    while (tries < MAX_TRIES) {
        int i = rand_int(0, size - 1);
        int j = rand_int(0, size - 1);

        if (arr[i] > arr[j]) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }

        tries++;
    }

    sort_array(size - 1);
}

int main() {
    srand(time(NULL));
    int size = rand_int(1, MAX_SIZE);

    rand_array(size);
    print_array(size);

    sort_array(size);
    printf("Sorted array: ");
    print_array(size);

    return 0;
}