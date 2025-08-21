//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Function to calculate the sum of all elements in an array
int array_sum(int *arr) {
    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += arr[i];
    }
    return sum;
}

// Function to calculate the difference between the largest and smallest element in an array
int array_diff(int *arr) {
    int min = arr[0];
    int max = arr[0];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    return max - min;
}

// Function to calculate the product of all elements in an array
long long int array_product(int *arr) {
    long long int product = 1;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        product *= arr[i];
    }
    return product;
}

// Function to calculate the average of all elements in an array
float array_average(int *arr) {
    int sum = array_sum(arr);
    return (float) sum / ARRAY_SIZE;
}

// Function to initialize an array with random integers
void array_init(int *arr) {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

int main() {
    int *arr;
    int sum, diff, product, avg;

    // Allocate memory for the array
    arr = (int *) malloc(ARRAY_SIZE * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Initialize the array with random integers
    array_init(arr);

    // Calculate and print the sum, difference, product, and average of the array elements
    sum = array_sum(arr);
    diff = array_diff(arr);
    product = array_product(arr);
    avg = array_average(arr);

    printf("Sum: %d\n", sum);
    printf("Difference: %d\n", diff);
    printf("Product: %lld\n", product);
    printf("Average: %.2f\n", avg);

    // Free the memory allocated to the array
    free(arr);

    return 0;
}