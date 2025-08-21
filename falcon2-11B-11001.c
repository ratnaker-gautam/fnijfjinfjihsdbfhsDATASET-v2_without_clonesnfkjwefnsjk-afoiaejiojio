//Falcon2-11B DATASET v1.0 Category: Greedy Algorithms ; Style: retro
#include <stdio.h>
#include <limits.h>

int main() {
    // Retro-style greeting
    printf("Welcome to the land of Greedy Algorithms!\n");

    // Get the size of the array
    int n;
    printf("Enter the size of the array: ");
    scanf("%d", &n);

    // Create an array of integers
    int arr[n];
    printf("Enter the elements of the array:\n");
    for(int i=0; i<n; i++) {
        scanf("%d", &arr[i]);
    }

    // Sort the array using Merge Sort
    int mergeSort(int arr[], int l, int r) {
        if(l < r) {
            int m = (l + r) / 2;
            mergeSort(arr, l, m);
            mergeSort(arr, m + 1, r);
            merge(arr, l, m, r);
        }
    }

    void merge(int arr[], int l, int m, int r) {
        int n1 = m - l + 1;
        int n2 = r - m;
        int L[n1], R[n2];

        for(int i=0; i<n1; i++) {
            L[i] = arr[l + i];
        }
        for(int j=0; j<n2; j++) {
            R[j] = arr[m + 1 + j];
        }

        int i = 0, j = 0, k = l;

        while(i < n1 && j < n2) {
            if(L[i] <= R[j]) {
                arr[k] = L[i];
                i++;
            } else {
                arr[k] = R[j];
                j++;
            }
            k++;
        }

        while(i < n1) {
            arr[k] = L[i];
            i++;
            k++;
        }

        while(j < n2) {
            arr[k] = R[j];
            j++;
            k++;
        }
    }

    // Print the sorted array
    printf("Sorted array:\n");
    for(int i=0; i<n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Retro-style farewell
    printf("Thank you for using the Greedy Algorithms!\n");

    return 0;
}