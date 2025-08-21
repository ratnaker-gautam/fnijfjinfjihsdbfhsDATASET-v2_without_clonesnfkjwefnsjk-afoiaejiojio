//Falcon2-11B DATASET v1.0 Category: Greedy Algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int min(int a, int b) {
    return (a < b)? a : b;
}

int max(int a, int b) {
    return (a > b)? a : b;
}

int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int greedy_sort(int arr[], int n) {
    int min_index = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[min_index]) {
            min_index = i;
        }
    }
    int temp = arr[min_index];
    arr[min_index] = arr[n - 1];
    arr[n - 1] = temp;
    int new_min_index = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[new_min_index]) {
            new_min_index = i;
        }
    }
    temp = arr[new_min_index];
    arr[new_min_index] = arr[n - 1];
    arr[n - 1] = temp;
    return min_index + 1;
}

int main() {
    int arr[] = {3, 4, 1, 5, 6};
    int n = sizeof(arr) / sizeof(arr[0]);
    int index = greedy_sort(arr, n);
    printf("The sorted array is: ");
    for (int i = 0; i < index; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}