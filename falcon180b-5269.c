//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

// Function to find the maximum value in an array
int findMax(int arr[], int n) {
    int max = arr[0];
    for(int i=1; i<n; i++) {
        if(arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to find the minimum value in an array
int findMin(int arr[], int n) {
    int min = arr[0];
    for(int i=1; i<n; i++) {
        if(arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
}

// Function to find the maximum difference between any two elements in an array
int findMaxDiff(int arr[], int n) {
    int maxDiff = 0;
    for(int i=0; i<n; i++) {
        for(int j=i+1; j<n; j++) {
            int diff = arr[j] - arr[i];
            if(diff > maxDiff) {
                maxDiff = diff;
            }
        }
    }
    return maxDiff;
}

// Function to find the maximum sum of any two elements in an array
int findMaxSum(int arr[], int n) {
    int maxSum = 0;
    for(int i=0; i<n; i++) {
        for(int j=i+1; j<n; j++) {
            int sum = arr[i] + arr[j];
            if(sum > maxSum) {
                maxSum = sum;
            }
        }
    }
    return maxSum;
}

// Function to find the maximum sum of any three elements in an array
int findMaxSum3(int arr[], int n) {
    int maxSum = 0;
    for(int i=0; i<n; i++) {
        for(int j=i+1; j<n; j++) {
            for(int k=j+1; k<n; k++) {
                int sum = arr[i] + arr[j] + arr[k];
                if(sum > maxSum) {
                    maxSum = sum;
                }
            }
        }
    }
    return maxSum;
}

int main() {
    int arr1[] = {1, 2, 3, 4, 5};
    int arr2[] = {5, 4, 3, 2, 1};
    int arr3[] = {1, 3, 5, 7, 9};
    int arr4[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int arr5[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    printf("Find Max: %d\n", findMax(arr1, 5));
    printf("Find Min: %d\n", findMin(arr2, 5));
    printf("Find Max Diff: %d\n", findMaxDiff(arr3, 5));
    printf("Find Max Sum: %d\n", findMaxSum(arr4, 9));
    printf("Find Max Sum3: %d\n", findMaxSum3(arr5, 10));

    return 0;
}