//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX

// Function to find the maximum value of two integers
int max(int a, int b) {
    return (a > b)? a : b;
}

// Function to find the minimum value of two integers
int min(int a, int b) {
    return (a < b)? a : b;
}

// Function to find the maximum profit from a given array
int maxProfit(int arr[], int n) {
    int minPrice = arr[0];
    int maxProfit = 0;

    for (int i = 1; i < n; i++) {
        if (arr[i] < minPrice) {
            minPrice = arr[i];
        } else if (arr[i] - minPrice > maxProfit) {
            maxProfit = arr[i] - minPrice;
        }
    }

    return maxProfit;
}

// Function to find the maximum profit from a given array using greedy algorithm
int maxProfitGreedy(int arr[], int n) {
    int maxProfit = 0;
    int minPrice = arr[0];

    for (int i = 1; i < n; i++) {
        if (arr[i] < minPrice) {
            minPrice = arr[i];
        } else if (arr[i] - minPrice > maxProfit) {
            maxProfit = arr[i] - minPrice;
        }
    }

    return maxProfit;
}

// Main function to test the above functions
int main() {
    int arr[] = { 10, 22, 9, 33, 21 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Maximum profit using maxProfit function: %d\n", maxProfit(arr, n));
    printf("Maximum profit using maxProfitGreedy function: %d\n", maxProfitGreedy(arr, n));

    return 0;
}