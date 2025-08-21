//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: peaceful
#include <stdio.h>

// A peaceful recursive function to print a range of numbers
void printRange(int start, int end) {
    if (start > end) {
        return; // Base case: stop when the start is greater than the end
    }

    printf("%d ", start); // Print the current number
    printRange(start + 1, end); // Recursively call the function for the next number
}

// A peaceful recursive function to calculate the sum of a range of numbers
int sumRange(int start, int end) {
    if (start > end) {
        return 0; // Base case: return 0 when the start is greater than the end
    }

    return start + sumRange(start + 1, end); // Recursively call the function for the next number and add it to the current number
}

// A peaceful recursive function to find the maximum of a range of numbers
int maxRange(int start, int end, int max) {
    if (start > end) {
        return max; // Base case: return the maximum when the start is greater than the end
    }

    if (start > max) {
        max = start; // Update the maximum if the current number is greater
    }

    return maxRange(start + 1, end, max); // Recursively call the function for the next number
}

// A peaceful recursive function to find the minimum of a range of numbers
int minRange(int start, int end, int min) {
    if (start > end) {
        return min; // Base case: return the minimum when the start is greater than the end
    }

    if (start < min) {
        min = start; // Update the minimum if the current number is smaller
    }

    return minRange(start + 1, end, min); // Recursively call the function for the next number
}

int main() {
    // Print a range of numbers
    printRange(1, 10);
    printf("\n");

    // Calculate the sum of a range of numbers
    int sum = sumRange(1, 10);
    printf("Sum: %d\n", sum);

    // Find the maximum of a range of numbers
    int max = maxRange(1, 10, 0);
    printf("Maximum: %d\n", max);

    // Find the minimum of a range of numbers
    int min = minRange(1, 10, 100);
    printf("Minimum: %d\n", min);

    return 0;
}