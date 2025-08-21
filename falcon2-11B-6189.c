//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>

void bucketSort(int arr[], int n)
{
    int i, j, min_elem, temp;
    int *bucket[100]; // Assuming maximum 100 elements in array

    for (i = 0; i < 100; i++) {
        bucket[i] = NULL;
    }

    for (i = 0; i < n; i++) {
        min_elem = arr[i];
        j = i;

        while (j < n && arr[j] < min_elem) {
            min_elem = arr[j];
            j++;
        }

        if (bucket[min_elem] == NULL) {
            bucket[min_elem] = (int *)malloc(sizeof(int));
        }

        bucket[min_elem][0] = arr[i];
        bucket[min_elem][1] = i;
    }

    for (i = 1; i < 100; i++) {
        if (bucket[i]!= NULL) {
            for (j = 0; j < bucket[i][0]; j++) {
                arr[bucket[i][1] + j] = bucket[i][j];
            }
        }
    }
}

int main()
{
    int arr[] = {64, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}