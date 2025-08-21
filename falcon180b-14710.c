//Falcon-180B DATASET v1.0 Category: Educational ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define RANGE 1000

// function prototypes
void generate_array(int arr[]);
void print_array(int arr[], int size);
void sort_array(int arr[], int size);
void paranoid_check(int arr[], int size);

int main() {
    int arr[SIZE];
    int i;
    srand(time(NULL)); // seed the random number generator with the current time

    printf("Generating array of size %d...\n", SIZE);
    generate_array(arr);
    print_array(arr, SIZE);

    printf("\nSorting array...\n");
    sort_array(arr, SIZE);
    print_array(arr, SIZE);

    printf("\nPerforming paranoid check...\n");
    paranoid_check(arr, SIZE);

    return 0;
}

// function to generate an array of random integers within a given range
void generate_array(int arr[]) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % RANGE;
    }
}

// function to print an array
void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// function to sort an array in ascending order
void sort_array(int arr[], int size) {
    for (int i = 0; i < size-1; i++) {
        for (int j = i+1; j < size; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// function to perform a paranoid check on an array
void paranoid_check(int arr[], int size) {
    for (int i = 0; i < size-1; i++) {
        if (arr[i] > arr[i+1]) {
            printf("Error: Array is not sorted correctly!\n");
            exit(1);
        }
    }
}