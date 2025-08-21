//Falcon-180B DATASET v1.0 Category: Sorting ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MIN_VALUE 1
#define MAX_VALUE 1000

int main() {
    int arr[MAX_SIZE];
    int n, i;
    double mean, median, mode;
    clock_t start, end;

    // generate random array of integers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
    }

    // get size of array from user
    printf("Enter size of array (max %d): ", MAX_SIZE);
    scanf("%d", &n);

    // sort array in ascending order
    for (i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // calculate mean, median, and mode
    mean = 0;
    for (i = 0; i < n; i++) {
        mean += arr[i];
    }
    mean /= n;

    median = arr[n / 2];

    mode = arr[0];
    int mode_count = 1;
    for (i = 1; i < n; i++) {
        if (arr[i] == mode) {
            mode_count++;
        } else if (mode_count < 2) {
            if (arr[i] > mode) {
                mode = arr[i];
                mode_count = 1;
            }
        }
    }

    // print results
    printf("Sorted array in ascending order:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Mean: %.2f\n", mean);
    printf("Median: %d\n", median);
    printf("Mode: %d (occurs %d times)\n", mode, mode_count);

    return 0;
}