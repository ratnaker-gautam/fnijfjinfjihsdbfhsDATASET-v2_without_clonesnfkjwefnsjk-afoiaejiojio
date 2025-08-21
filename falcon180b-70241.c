//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of elements in the array
#define SIZE 10

// Function to generate a random array of integers
void generate_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to calculate the sum of the elements in the array
int calculate_sum(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// Function to calculate the average of the elements in the array
double calculate_average(int arr[], int size) {
    int sum = calculate_sum(arr, size);
    double avg = (double) sum / size;
    return avg;
}

// Function to calculate the standard deviation of the elements in the array
double calculate_std_dev(int arr[], int size) {
    int sum = calculate_sum(arr, size);
    double avg = calculate_average(arr, size);
    double std_dev = 0.0;
    for (int i = 0; i < size; i++) {
        std_dev += pow((arr[i] - avg), 2);
    }
    std_dev = sqrt(std_dev / size);
    return std_dev;
}

// Main function
int main() {
    int arr[SIZE];
    generate_array(arr, SIZE);
    printf("The array is: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    printf("The sum of the elements in the array is: %d\n", calculate_sum(arr, SIZE));
    printf("The average of the elements in the array is: %.2f\n", calculate_average(arr, SIZE));
    printf("The standard deviation of the elements in the array is: %.2f\n", calculate_std_dev(arr, SIZE));
    return 0;
}