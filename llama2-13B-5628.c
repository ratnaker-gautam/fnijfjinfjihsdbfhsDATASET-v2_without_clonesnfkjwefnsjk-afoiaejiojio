//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

int main() {
    int n = 10; // initialize a random number between 1 and 10
    int arr[n]; // initialize an array of integers

    // generate a random array of integers
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10 + 1;
    }

    // find the maximum and minimum values in the array
    int max_val = arr[0];
    int min_val = arr[0];

    for (int i = 1; i < n; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
        if (arr[i] < min_val) {
            min_val = arr[i];
        }
    }

    // print the maximum and minimum values
    printf("Maximum value: %d\n", max_val);
    printf("Minimum value: %d\n", min_val);

    // find the average value in the array
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    int avg = sum / n;
    printf("Average value: %d\n", avg);

    // find the median value in the array
    int med = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > med) {
            med = arr[i];
        }
    }
    printf("Median value: %d\n", med);

    // find the mode value in the array (the most frequent value)
    int mode = arr[0];
    int count = 1;
    for (int i = 1; i < n; i++) {
        if (arr[i] == mode) {
            count++;
        } else {
            mode = arr[i];
            count = 1;
        }
    }
    printf("Mode value: %d (%d times)\n", mode, count);

    return 0;
}