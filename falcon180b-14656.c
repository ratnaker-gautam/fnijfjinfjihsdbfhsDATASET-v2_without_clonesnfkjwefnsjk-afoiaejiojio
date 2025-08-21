//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int arr[MAX_SIZE];
    int n, i;

    // Fill array with random numbers
    srand(time(NULL));
    for(i=0; i<MAX_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    // Sort the array using merge sort
    merge_sort(arr, 0, MAX_SIZE-1);

    // Print the sorted array
    printf("Sorted array: ");
    for(i=0; i<MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

// Merge sort function
void merge_sort(int arr[], int left, int right) {
    int mid, i, j;

    if(left < right) {
        mid = left + (right - left) / 2;

        // Sort first and second halves
        merge_sort(arr, left, mid);
        merge_sort(arr, mid+1, right);

        // Merge the sorted halves
        i = left;
        j = mid+1;
        int temp[MAX_SIZE];
        int k = 0;

        while(i <= mid && j <= right) {
            if(arr[i] <= arr[j]) {
                temp[k++] = arr[i++];
            } else {
                temp[k++] = arr[j++];
            }
        }

        while(i <= mid) {
            temp[k++] = arr[i++];
        }

        while(j <= right) {
            temp[k++] = arr[j++];
        }

        for(i=left; i<=right; i++) {
            arr[i] = temp[i-left];
        }
    }
}