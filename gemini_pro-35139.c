//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PARANOIA_LEVEL 9  // Adjust for desired level of paranoia

// Function to recursively calculate the factorial of a number
int factorial(int n) {
    // Check base case
    if (n == 0) {
        return 1;
    }

    // Perform paranoid checks
    if (n < 0) {
        fprintf(stderr, "ERROR: Negative factorial not allowed\n");
        exit(EXIT_FAILURE);
    }
    if (n > 100) {
        fprintf(stderr, "WARNING: Factorial of large numbers may cause stack overflow\n");
    }

    // Recursively calculate the factorial
    return n * factorial(n - 1);
}

// Function to recursively print a string in reverse
void reverse_string(char *str) {
    // Check base case
    if (*str == '\0') {
        return;
    }

    // Perform paranoid checks
    if (strlen(str) > 1000) {
        fprintf(stderr, "WARNING: Reversing very long strings may cause stack overflow\n");
    }

    // Recursively print the string in reverse
    reverse_string(str + 1);
    printf("%c", *str);
}

// Function to recursively find the maximum element in an array
int max_element(int *arr, int size) {
    // Check base case
    if (size == 1) {
        return arr[0];
    }

    // Perform paranoid checks
    if (size <= 0) {
        fprintf(stderr, "ERROR: Empty array or negative size\n");
        exit(EXIT_FAILURE);
    }
    if (size > 100000) {
        fprintf(stderr, "WARNING: Searching large arrays may cause stack overflow\n");
    }

    // Recursively find the maximum element
    int max = max_element(arr + 1, size - 1);
    if (arr[0] > max) {
        max = arr[0];
    }
    return max;
}

int main() {
    // Set paranoia level
    setenv("PARANOIA_LEVEL", getenv("PARANOIA_LEVEL") ?: "9", 1);

    // Perform paranoid checks
    if (PARANOIA_LEVEL < 1 || PARANOIA_LEVEL > 10) {
        fprintf(stderr, "ERROR: Invalid paranoia level\n");
        exit(EXIT_FAILURE);
    }
    if (getenv("PARANOIA_LEVEL") == NULL) {
        fprintf(stderr, "WARNING: PARANOIA_LEVEL not set in environment\n");
    }

    // Call recursive functions with paranoid checks
    int n = 5;
    printf("Factorial of %d: %d\n", n, factorial(n));

    char *str = "Hello, World!";
    printf("Reverse string: ");
    reverse_string(str);
    printf("\n");

    int arr[] = {1, 3, 5, 7, 9};
    int size = sizeof(arr) / sizeof(arr[0]);
    printf("Maximum element in the array: %d\n", max_element(arr, size));

    return EXIT_SUCCESS;
}