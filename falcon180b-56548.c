//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUMBERS 100

// Function to find the maximum value in an array
int findMax(int arr[], int n){
    int max = arr[0];
    for(int i=1; i<n; i++){
        if(arr[i] > max){
            max = arr[i];
        }
    }
    return max;
}

// Function to find the minimum value in an array
int findMin(int arr[], int n){
    int min = arr[0];
    for(int i=1; i<n; i++){
        if(arr[i] < min){
            min = arr[i];
        }
    }
    return min;
}

// Function to find the maximum sum of a subarray with at most k elements
int findMaxSum(int arr[], int n, int k){
    int maxSum = 0;
    for(int i=0; i<n; i++){
        int sum = 0;
        for(int j=i; j<n && j-i<k; j++){
            sum += arr[j];
        }
        if(sum > maxSum){
            maxSum = sum;
        }
    }
    return maxSum;
}

// Function to find the maximum sum of a subarray with at most k elements, using brute force
int findMaxSumBruteForce(int arr[], int n, int k){
    int maxSum = 0;
    for(int i=0; i<n-k+1; i++){
        int sum = 0;
        for(int j=i; j<i+k; j++){
            sum += arr[j];
        }
        if(sum > maxSum){
            maxSum = sum;
        }
    }
    return maxSum;
}

int main(){
    // Example usage
    int arr[] = {1, 2, 3, 4, 5};
    int n = sizeof(arr)/sizeof(arr[0]);
    int k = 2;
    int max = findMax(arr, n);
    int min = findMin(arr, n);
    int maxSum = findMaxSum(arr, n, k);
    int maxSumBruteForce = findMaxSumBruteForce(arr, n, k);
    printf("Maximum value: %d\n", max);
    printf("Minimum value: %d\n", min);
    printf("Maximum sum of a subarray with at most %d elements: %d\n", k, maxSum);
    printf("Maximum sum of a subarray with at most %d elements (brute force): %d\n", k, maxSumBruteForce);
    return 0;
}