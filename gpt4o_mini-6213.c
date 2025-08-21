//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform bucket sort on an array with multiple variables (in this case, x, y, and z coordinates)
void bucketSort(float arr[][3], int n) {
    // Step 1: Create n empty buckets
    float** buckets = (float**) malloc(n * sizeof(float*));
    int* bucketCount = (int*) malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        buckets[i] = (float*) malloc(n * 3 * sizeof(float)); // each bucket can hold n elements, with 3 coordinates each
        bucketCount[i] = 0; // initialize the count of points in each bucket
    }

    // Step 2: Calculate the range of values for each dimension
    float maxX = arr[0][0], minX = arr[0][0];
    float maxY = arr[0][1], minY = arr[0][1];
    float maxZ = arr[0][2], minZ = arr[0][2];

    for (int i = 0; i < n; i++) {
        if (arr[i][0] > maxX) maxX = arr[i][0];
        if (arr[i][0] < minX) minX = arr[i][0];
        if (arr[i][1] > maxY) maxY = arr[i][1];
        if (arr[i][1] < minY) minY = arr[i][1];
        if (arr[i][2] > maxZ) maxZ = arr[i][2];
        if (arr[i][2] < minZ) minZ = arr[i][2];
    }

    // Calculate the gap for each bucket based on the value ranges
    float rangeX = (maxX - minX) / n;
    float rangeY = (maxY - minY) / n;
    float rangeZ = (maxZ - minZ) / n;

    // Step 3: Distribute input array values into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndexX = (int)((arr[i][0] - minX) / rangeX);
        int bucketIndexY = (int)((arr[i][1] - minY) / rangeY);
        int bucketIndexZ = (int)((arr[i][2] - minZ) / rangeZ);

        // Limit the bucket index to be within bounds
        bucketIndexX = bucketIndexX < n ? bucketIndexX : n - 1;
        bucketIndexY = bucketIndexY < n ? bucketIndexY : n - 1;
        bucketIndexZ = bucketIndexZ < n ? bucketIndexZ : n - 1;

        int bucketIndex = bucketIndexX * (n * n) + bucketIndexY * n + bucketIndexZ; // Create a linear index for 3D bucket

        // Store the value in the calculated bucket
        buckets[bucketIndex][bucketCount[bucketIndex]] = arr[i][0];
        buckets[bucketIndex][bucketCount[bucketIndex] + 1] = arr[i][1];
        buckets[bucketIndex][bucketCount[bucketIndex] + 2] = arr[i][2];
        bucketCount[bucketIndex] += 3; // Increment by 3 for x, y, z
    }

    // Step 4: Sort each bucket using insertion sort and concatenate results
    int index = 0;
    for (int i = 0; i < n * n * n; i++) {
        if (bucketCount[i] > 0) {
            // Sort the non-empty buckets using insertion sort
            for (int j = 0; j < bucketCount[i] / 3; j++) {
                for (int k = j + 1; k < bucketCount[i] / 3; k++) {
                    if (buckets[i][3 * j] > buckets[i][3 * k]) {
                        float tempX = buckets[i][3 * j];
                        float tempY = buckets[i][3 * j + 1];
                        float tempZ = buckets[i][3 * j + 2];
                        buckets[i][3 * j] = buckets[i][3 * k];
                        buckets[i][3 * j + 1] = buckets[i][3 * k + 1];
                        buckets[i][3 * j + 2] = buckets[i][3 * k + 2];
                        buckets[i][3 * k] = tempX;
                        buckets[i][3 * k + 1] = tempY;
                        buckets[i][3 * k + 2] = tempZ;
                    }
                }
            }
            // Concatenate sorted bucket into main array
            for (int j = 0; j < bucketCount[i]; j++) {
                arr[index][0] = buckets[i][j];
                arr[index][1] = buckets[i][j + 1];
                arr[index][2] = buckets[i][j + 2];
                index++;
            }
        }
    }

    // Free allocated memory
    for (int i = 0; i < n; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketCount);
}

// Function to print the sorted multivariable array
void printArray(float arr[][3], int n) {
    for (int i = 0; i < n; i++) {
        printf("Point %d: (%.2f, %.2f, %.2f)\n", i + 1, arr[i][0], arr[i][1], arr[i][2]);
    }
}

int main() {
    // Define an array of points (x, y, z)
    float points[10][3] = {
        {0.5, 1.2, 3.4}, {2.2, 2.9, 1.1}, {1.5, 2.0, 3.7},
        {3.5, 1.5, 2.4}, {0.3, 1.1, 0.9}, {4.0, 3.5, 5.0},
        {3.3, 4.2, 1.2}, {2.1, 0.8, 3.3}, {1.0, 1.0, 1.0},
        {2.5, 2.5, 2.5}
    };

    int n = sizeof(points) / sizeof(points[0]);

    printf("Original array:\n");
    printArray(points, n);

    // Sort the points using bucket sort
    bucketSort(points, n);

    printf("\nSorted array:\n");
    printArray(points, n);

    return 0;
}