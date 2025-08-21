//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

// Function to generate random integers
int generate_random(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to calculate the sum of an array
int calculate_sum(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// Function to sort an array using quicksort
void quicksort(int arr[], int left, int right) {
    int i = left, j = right;
    int tmp;
    int pivot = arr[(left + right) / 2];

    /* partition */
    while (i <= j) {
        while (arr[i] < pivot)
            i++;
        while (arr[j] > pivot)
            j--;
        if (i <= j) {
            tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    }

    /* recursion */
    if (left < j)
        quicksort(arr, left, j);
    if (i < right)
        quicksort(arr, i, right);
}

int main() {
    int size = MAX_SIZE;
    int arr[MAX_SIZE];
    int sum;

    // Generate random integers and store them in the array
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = generate_random(1, 100);
    }

    // Sort the array using quicksort
    quicksort(arr, 0, size - 1);

    // Calculate the sum of the sorted array
    sum = calculate_sum(arr, size);

    // Print the sum
    printf("The sum of the sorted array is: %d\n", sum);

    return 0;
}