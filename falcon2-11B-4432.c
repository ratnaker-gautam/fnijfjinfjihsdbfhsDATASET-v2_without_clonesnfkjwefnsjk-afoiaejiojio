//Falcon2-11B DATASET v1.0 Category: Benchmarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to count the number of unique elements in an array
int countUnique(int arr[], int size) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        int temp = arr[i];
        int index = 0;
        for (int j = 0; j < size; j++) {
            if (arr[j] == temp) {
                index = j;
                break;
            }
        }
        if (index == 0) {
            count++;
        }
    }
    return count;
}

int main() {
    int size = 1000;
    int arr[size];
    srand(time(NULL));

    // Fill the array with random integers
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 101;
    }

    // Benchmarking
    clock_t start, end;
    double elapsed;
    start = clock();
    int uniqueCount = countUnique(arr, size);
    end = clock();
    elapsed = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Repeat the process 100 times to get an average execution time
    for (int i = 0; i < 100; i++) {
        clock_t start, end;
        start = clock();
        int uniqueCount = countUnique(arr, size);
        end = clock();
        elapsed += ((double)(end - start)) / CLOCKS_PER_SEC;
    }
    elapsed /= 100;

    // Print the average execution time
    printf("Average execution time: %.3f seconds\n", elapsed);

    return 0;
}