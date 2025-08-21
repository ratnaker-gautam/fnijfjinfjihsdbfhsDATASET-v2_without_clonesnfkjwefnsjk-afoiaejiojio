//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Function to calculate the median of an array
double calculateMedian(int arr[], int size) {
    int mid = size / 2;
    int medianIndex = mid;

    if (size % 2 == 0) {
        medianIndex = mid - 1;
    }

    return arr[medianIndex];
}

// Function to find the mode of an array
int findMode(int arr[], int size) {
    int maxCount = 0;
    int maxCountIndex = 0;

    for (int i = 0; i < size; i++) {
        int count = 1;
        int index = i;

        for (int j = i + 1; j < size; j++) {
            if (arr[j] == arr[i]) {
                count++;
                index = j;
            } else {
                break;
            }
        }

        if (count > maxCount) {
            maxCount = count;
            maxCountIndex = index;
        }
    }

    return arr[maxCountIndex];
}

int main() {
    // Example data
    int data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int size = sizeof(data) / sizeof(data[0]);

    // Calculate median
    double median = calculateMedian(data, size);
    printf("Median: %f\n", median);

    // Find mode
    int mode = findMode(data, size);
    printf("Mode: %d\n", mode);

    return 0;
}