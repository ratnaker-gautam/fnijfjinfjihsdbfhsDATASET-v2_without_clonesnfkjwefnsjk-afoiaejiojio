//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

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

// Function to find the maximum difference between two elements in an array
int findMaxDiff(int arr[], int n) {
    int maxDiff = 0;
    int max = findMax(arr, n);
    int min = findMin(arr, n);
    for(int i=0; i<n; i++) {
        if(arr[i] == max) {
            int j = i+1;
            while(j<n && arr[j] == max) {
                j++;
            }
            if(j < n && arr[j] == min) {
                maxDiff = max - min;
            }
        }
    }
    return maxDiff;
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int n = sizeof(arr)/sizeof(arr[0]);
    int maxDiff = findMaxDiff(arr, n);
    printf("Maximum difference between two elements in the array is: %d\n", maxDiff);
    return 0;
}