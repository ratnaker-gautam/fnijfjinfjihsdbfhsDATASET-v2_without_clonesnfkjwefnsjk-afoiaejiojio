//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Function to generate a random number between 1 and 100
int generateRandomNumber() {
    return rand() % MAX_NUM + 1;
}

// Function to calculate the sum of all even numbers in an array
int calculateSumOfEvenNumbers(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] % 2 == 0) {
            sum += arr[i];
        }
    }
    return sum;
}

// Function to calculate the average of an array
double calculateAverage(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return (double) sum / size;
}

int main() {
    srand(time(NULL)); // Initialize random seed with current time

    // Generate an array of random numbers
    int arr[MAX_NUM];
    for (int i = 0; i < MAX_NUM; i++) {
        arr[i] = generateRandomNumber();
    }

    // Calculate the sum and average of all even numbers in the array
    int sum = calculateSumOfEvenNumbers(arr, MAX_NUM);
    double avg = calculateAverage(arr, MAX_NUM);

    // Print the results
    printf("Array of random numbers:\n");
    for (int i = 0; i < MAX_NUM; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nSum of all even numbers: %d\n", sum);
    printf("Average of all numbers: %.2f\n", avg);

    return 0;
}