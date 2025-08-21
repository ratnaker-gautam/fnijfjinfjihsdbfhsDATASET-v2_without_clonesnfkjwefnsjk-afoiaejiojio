//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_VALUE 1000000

// Function to generate random integers
int generate_random_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to calculate the sum of all elements in an array
int array_sum(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// Function to calculate the average of all elements in an array
double array_average(int arr[], int size) {
    int sum = array_sum(arr, size);
    return (double) sum / size;
}

// Function to calculate the standard deviation of an array
double array_stddev(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += pow(arr[i] - array_average(arr, size), 2);
    }
    return sqrt(sum / size);
}

// Function to generate an array of random integers
void generate_random_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = generate_random_int(1, MAX_VALUE);
    }
}

// Function to print an array
void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[MAX_SIZE];
    int size = MAX_SIZE;

    // Generate random array
    generate_random_array(arr, size);

    // Calculate sum, average, and standard deviation
    int sum = array_sum(arr, size);
    double avg = array_average(arr, size);
    double stddev = array_stddev(arr, size);

    // Print results
    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", avg);
    printf("Standard Deviation: %.2f\n", stddev);

    // Print array
    printf("Array:\n");
    print_array(arr, size);

    return 0;
}