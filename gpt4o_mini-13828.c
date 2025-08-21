//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: complex
#include <stdio.h>

// Function to calculate the nth Fibonacci number recursively
int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// Function to print a pattern of stars recursively
void printStarPattern(int n, int current) {
    if (current > n) {
        return;
    }
    for (int i = 0; i < current; i++) {
        printf("* ");
    }
    printf("\n");
    printStarPattern(n, current + 1);
}

// Function to reverse a string recursively
void reverseString(char *str, int start, int end) {
    if (start >= end) {
        return;
    }
    char temp = str[start];
    str[start] = str[end];
    str[end] = temp;
    reverseString(str, start + 1, end - 1);
}

// Function to perform binary search recursively
int binarySearch(int arr[], int l, int r, int x) {
    if (r >= l) {
        int mid = l + (r - l) / 2;
        if (arr[mid] == x) {
            return mid;
        }
        if (arr[mid] > x) {
            return binarySearch(arr, l, mid - 1, x);
        }
        return binarySearch(arr, mid + 1, r, x);
    }
    return -1;
}

// Helper function to print an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to generate permutations of a string recursively
void swap(char *x, char *y) {
    char temp;
    temp = *x;
    *x = *y;
    *y = temp;
}

void permute(char *str, int l, int r) {
    if (l == r) {
        printf("%s\n", str);
    } else {
        for (int i = l; i <= r; i++) {
            swap((str + l), (str + i));
            permute(str, l + 1, r);
            swap((str + l), (str + i)); // backtrack
        }
    }
}

int main() {
    int n = 10;
    printf("Fibonacci series up to %d terms:\n", n);
    for (int i = 0; i < n; i++) {
        printf("%d ", fibonacci(i));
    }
    printf("\n\n");

    int starCount = 5;
    printf("Star Pattern:\n");
    printStarPattern(starCount, 1);
    printf("\n");

    char str[] = "hello";
    int len = sizeof(str)/sizeof(str[0]) - 1; // excluding null char
    printf("Original string: %s\n", str);
    reverseString(str, 0, len - 1);
    printf("Reversed string: %s\n\n", str);

    int arr[] = {2, 3, 4, 10, 40};
    int size = sizeof(arr)/sizeof(arr[0]);
    int x = 10;
    printf("Given array: ");
    printArray(arr, size);
    int result = binarySearch(arr, 0, size - 1, x);
    (result == -1) ? printf("Element is not present in array\n")
                   : printf("Element found at index: %d\n\n", result);

    char permStr[] = "ABC";
    printf("Permutations of the string:\n");
    permute(permStr, 0, 2);

    return 0;
}