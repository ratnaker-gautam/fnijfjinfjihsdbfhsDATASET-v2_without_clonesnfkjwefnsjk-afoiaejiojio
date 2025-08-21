//Code Llama-13B DATASET v1.0 Category: Benchmarking ; Style: genius
// Genius Benchmarking Program
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Global variables
int arr[10000];
int n = 10000;

// Function to generate random numbers
void generate_random_numbers() {
    srand(time(0));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }
}

// Function to sort the array
void sort_array(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// Function to find the largest number in the array
int find_largest_number() {
    int largest = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > largest) {
            largest = arr[i];
        }
    }
    return largest;
}

// Main function
int main() {
    generate_random_numbers();
    sort_array(arr, n);
    int largest = find_largest_number();
    printf("The largest number in the array is: %d\n", largest);
    return 0;
}