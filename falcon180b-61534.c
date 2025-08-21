//Falcon-180B DATASET v1.0 Category: Educational ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Function to generate a random number between min and max
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to fill an array with random numbers
void fill_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand_int(1, 100);
    }
}

// Function to sort an array using bubble sort
void bubble_sort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to print an array
void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    int size = rand_int(1, MAX_SIZE); // Generate a random array size between 1 and 100
    int arr[size]; // Declare an array of the generated size

    fill_array(arr, size); // Fill the array with random numbers

    printf("Original array:\n");
    print_array(arr, size);

    bubble_sort(arr, size); // Sort the array using bubble sort

    printf("Sorted array:\n");
    print_array(arr, size);

    return 0;
}