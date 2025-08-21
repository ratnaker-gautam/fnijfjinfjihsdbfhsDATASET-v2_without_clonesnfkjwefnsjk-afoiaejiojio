//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// Function to find the maximum sum of a subarray using Greedy Algorithm
int maxSubArraySum(int arr[], int n) {
    int max_sum = arr[0];
    int curr_sum = arr[0];

    for (int i = 1; i < n; i++) {
        curr_sum += arr[i];

        if (curr_sum > max_sum) {
            max_sum = curr_sum;
        }

        if (curr_sum < 0) {
            curr_sum = 0;
        }
    }

    return max_sum;
}

// Function to find the minimum sum of a subarray using Greedy Algorithm
int minSubArraySum(int arr[], int n) {
    int min_sum = arr[0];
    int curr_sum = arr[0];

    for (int i = 1; i < n; i++) {
        curr_sum += arr[i];

        if (curr_sum < min_sum) {
            min_sum = curr_sum;
        }
    }

    return min_sum;
}

// Function to find the maximum sum of a subarray with at most k elements using Greedy Algorithm
int maxSubArraySumK(int arr[], int n, int k) {
    int max_sum = arr[0];
    int curr_sum = arr[0];
    int start_index = 0;

    for (int i = 0; i < n; i++) {
        curr_sum += arr[i];

        if (curr_sum > max_sum) {
            max_sum = curr_sum;
            start_index = i - k + 1;
        }

        if (curr_sum < 0) {
            curr_sum = 0;
            start_index = i + 1;
        }
    }

    return max_sum;
}

// Function to find the minimum sum of a subarray with at most k elements using Greedy Algorithm
int minSubArraySumK(int arr[], int n, int k) {
    int min_sum = arr[0];
    int curr_sum = arr[0];
    int start_index = 0;

    for (int i = 0; i < n; i++) {
        curr_sum += arr[i];

        if (curr_sum < min_sum) {
            min_sum = curr_sum;
            start_index = i - k + 1;
        }
    }

    return min_sum;
}

int main() {
    int arr1[] = { -2, 1, -3, 4, -1, 2, 1, -5, 4 };
    int n1 = sizeof(arr1) / sizeof(arr1[0]);

    printf("Maximum sum of a subarray: %d\n", maxSubArraySum(arr1, n1));
    printf("Minimum sum of a subarray: %d\n", minSubArraySum(arr1, n1));

    int arr2[] = { -2, 1, -3, 4, -1, 2, 1, -5, 4 };
    int k2 = 4;
    int n2 = sizeof(arr2) / sizeof(arr2[0]);

    printf("Maximum sum of a subarray with at most %d elements: %d\n", k2, maxSubArraySumK(arr2, n2, k2));
    printf("Minimum sum of a subarray with at most %d elements: %d\n", k2, minSubArraySumK(arr2, n2, k2));

    return 0;
}