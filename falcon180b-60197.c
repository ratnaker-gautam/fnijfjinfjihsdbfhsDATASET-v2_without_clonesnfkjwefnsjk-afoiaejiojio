//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int arr[MAX_SIZE];
    int i, j, k, n, m;
    clock_t start, end;
    double cpu_time_used;

    // initialize the array
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // prompt the user for the size of the array to sort
    printf("Enter the size of the array to sort: ");
    scanf("%d", &n);

    // sort the array using bubble sort
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // prompt the user for the number of times to repeat the search
    printf("Enter the number of times to repeat the search: ");
    scanf("%d", &m);

    // perform the search and measure the CPU time used
    start = clock();
    for (k = 0; k < m; k++) {
        for (i = 0; i < n - 1; i++) {
            if (arr[i] > arr[i + 1]) {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
            }
        }
    }
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    // print the results
    printf("The sorted array is:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    printf("The CPU time used for the search is %.2f seconds.\n", cpu_time_used);

    return 0;
}