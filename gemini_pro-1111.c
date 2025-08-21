//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

// Print a binary representation of a number
void print_binary(int n) {
    if (n > 1) {
        print_binary(n / 2);
    }
    printf("%d", n % 2);
}

// Reverse a string
char *reverse_string(char *str) {
    if (*str == '\0') {
        return str;
    }
    char *reversed = reverse_string(str + 1);
    *reversed++ = *str;
    *reversed = '\0';
    return reversed;
}

// Find the maximum element in an array
int find_max(int *arr, int n) {
    if (n == 1) {
        return arr[0];
    }
    int max = find_max(arr + 1, n - 1);
    return max > *arr ? max : *arr;
}

// Sum the elements of an array
int sum_array(int *arr, int n) {
    if (n == 1) {
        return *arr;
    }
    return *arr + sum_array(arr + 1, n - 1);
}

// Calculate the factorial of a number
int factorial(int n) {
    if (n == 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

// Generate a Fibonacci sequence
int *fibonacci(int n) {
    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }
    int *fib = malloc(sizeof(int) * n);
    fib[0] = 0;
    fib[1] = 1;
    for (int i = 2; i < n; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }
    return fib;
}

// Merge two sorted arrays
int *merge_sorted_arrays(int *arr1, int n1, int *arr2, int n2) {
    if (n1 == 0) {
        return arr2;
    }
    if (n2 == 0) {
        return arr1;
    }
    int *merged = malloc(sizeof(int) * (n1 + n2));
    int i1 = 0, i2 = 0, i = 0;
    while (i1 < n1 && i2 < n2) {
        if (arr1[i1] < arr2[i2]) {
            merged[i++] = arr1[i1++];
        } else {
            merged[i++] = arr2[i2++];
        }
    }
    while (i1 < n1) {
        merged[i++] = arr1[i1++];
    }
    while (i2 < n2) {
        merged[i++] = arr2[i2++];
    }
    return merged;
}

// Quick sort an array
void quick_sort(int *arr, int n) {
    if (n <= 1) {
        return;
    }
    int pivot = arr[n / 2];
    int i = 0, j = n - 1;
    while (i <= j) {
        while (arr[i] < pivot) {
            i++;
        }
        while (arr[j] > pivot) {
            j--;
        }
        if (i <= j) {
            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    }
    quick_sort(arr, i);
    quick_sort(arr + i, n - i);
}

// Merge sort an array
void merge_sort(int *arr, int n) {
    if (n <= 1) {
        return;
    }
    int mid = n / 2;
    int *arr1 = malloc(sizeof(int) * mid);
    int *arr2 = malloc(sizeof(int) * (n - mid));
    for (int i = 0; i < mid; i++) {
        arr1[i] = arr[i];
    }
    for (int i = mid; i < n; i++) {
        arr2[i - mid] = arr[i];
    }
    merge_sort(arr1, mid);
    merge_sort(arr2, n - mid);
    int *merged = merge_sorted_arrays(arr1, mid, arr2, n - mid);
    for (int i = 0; i < n; i++) {
        arr[i] = merged[i];
    }
    free(arr1);
    free(arr2);
    free(merged);
}

int main(void) {
    int n = 10;
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    char str[] = "Hello world!";

    printf("Binary representation of %d: ", n);
    print_binary(n);
    printf("\n");

    printf("Reversed string: %s\n", reverse_string(str));

    printf("Maximum element in the array: %d\n", find_max(arr, n));

    printf("Sum of the elements in the array: %d\n", sum_array(arr, n));

    printf("Factorial of %d: %d\n", n, factorial(n));

    printf("Fibonacci sequence of length %d: ", n);
    int *fib = fibonacci(n);
    for (int i = 0; i < n; i++) {
        printf("%d ", fib[i]);
    }
    printf("\n");

    int arr1[] = {1, 3, 5, 7, 9};
    int n1 = sizeof(arr1) / sizeof(arr1[0]);
    int arr2[] = {2, 4, 6, 8, 10};
    int n2 = sizeof(arr2) / sizeof(arr2[0]);
    printf("Merged sorted arrays: ");
    int *merged = merge_sorted_arrays(arr1, n1, arr2, n2);
    for (int i = 0; i < n1 + n2; i++) {
        printf("%d ", merged[i]);
    }
    printf("\n");

    printf("Quick sorted array: ");
    quick_sort(arr, n);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Merge sorted array: ");
    merge_sort(arr, n);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}