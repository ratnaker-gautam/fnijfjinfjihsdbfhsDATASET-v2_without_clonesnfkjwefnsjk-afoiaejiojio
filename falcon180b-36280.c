//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: genious
#include <stdio.h>
#include <stdlib.h>

// Function to find the maximum value in an array
int max(int arr[], int n) {
    int max = arr[0];
    for(int i=1; i<n; i++) {
        if(arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to find the maximum sum of a subarray
int max_subarray_sum(int arr[], int n) {
    int max_sum = 0;
    int curr_sum = 0;
    for(int i=0; i<n; i++) {
        curr_sum += arr[i];
        if(curr_sum > max_sum) {
            max_sum = curr_sum;
        }
        if(curr_sum < 0) {
            curr_sum = 0;
        }
    }
    return max_sum;
}

// Function to find the maximum sum of a subarray with given length
int max_subarray_sum_with_length(int arr[], int n, int k) {
    int max_sum = 0;
    int curr_sum = 0;
    for(int i=0; i<n; i++) {
        curr_sum += arr[i];
        if(curr_sum > max_sum) {
            max_sum = curr_sum;
        }
        if(curr_sum < 0) {
            curr_sum = 0;
        }
        if(i >= k) {
            curr_sum -= arr[i-k];
        }
    }
    return max_sum;
}

int main() {
    int arr1[] = {1, 2, 3, 4, 5};
    int n1 = sizeof(arr1)/sizeof(arr1[0]);
    int max1 = max(arr1, n1);
    printf("Maximum value in array 1: %d\n", max1);

    int arr2[] = {1, -2, 3, -4, 5};
    int n2 = sizeof(arr2)/sizeof(arr2[0]);
    int max_sum2 = max_subarray_sum(arr2, n2);
    printf("Maximum sum of subarray in array 2: %d\n", max_sum2);

    int arr3[] = {1, -2, 3, -4, 5};
    int n3 = sizeof(arr3)/sizeof(arr3[0]);
    int max_sum3 = max_subarray_sum_with_length(arr3, n3, 3);
    printf("Maximum sum of subarray with length 3 in array 3: %d\n", max_sum3);

    return 0;
}