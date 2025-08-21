//Falcon-180B DATASET v1.0 Category: System administration ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the mean of an array of numbers
double calculate_mean(int arr[], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return (double)sum / n;
}

// Function to calculate the standard deviation of an array of numbers
double calculate_std_dev(int arr[], int n) {
    double mean = calculate_mean(arr, n);
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += pow((arr[i] - mean), 2);
    }
    return sqrt(sum / n);
}

int main() {
    int arr1[] = {1, 2, 3, 4, 5};
    int arr2[] = {6, 7, 8, 9, 10};
    int arr3[] = {11, 12, 13, 14, 15};
    int n1 = sizeof(arr1) / sizeof(arr1[0]);
    int n2 = sizeof(arr2) / sizeof(arr2[0]);
    int n3 = sizeof(arr3) / sizeof(arr3[0]);

    printf("Array 1: ");
    for (int i = 0; i < n1; i++) {
        printf("%d ", arr1[i]);
    }
    printf("\n");

    printf("Array 2: ");
    for (int i = 0; i < n2; i++) {
        printf("%d ", arr2[i]);
    }
    printf("\n");

    printf("Array 3: ");
    for (int i = 0; i < n3; i++) {
        printf("%d ", arr3[i]);
    }
    printf("\n");

    printf("Mean of Array 1: %.2f\n", calculate_mean(arr1, n1));
    printf("Mean of Array 2: %.2f\n", calculate_mean(arr2, n2));
    printf("Mean of Array 3: %.2f\n", calculate_mean(arr3, n3));

    printf("Standard Deviation of Array 1: %.2f\n", calculate_std_dev(arr1, n1));
    printf("Standard Deviation of Array 2: %.2f\n", calculate_std_dev(arr2, n2));
    printf("Standard Deviation of Array 3: %.2f\n", calculate_std_dev(arr3, n3));

    return 0;
}