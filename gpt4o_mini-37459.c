//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Function to merge two halves
void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int* L = (int*) malloc(n1 * sizeof(int));
    int* R = (int*) malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    i = 0; 
    j = 0; 
    k = left;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

// Recursive function to implement merge sort
void merge_sort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Function to print the array
void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to generate random numbers
void generate_random_numbers(int arr[], int size) {
    srand(time(0)); // Seed the random number generator
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Generate numbers between 0 and 99
    }
}

int main() {
    int arr[SIZE];
    
    generate_random_numbers(arr, SIZE);
    
    printf("Surprise! Here are the original random numbers:\n");
    print_array(arr, SIZE);
    
    // Calling merge_sort to sort the array
    printf("Sorting the array...\n");
    merge_sort(arr, 0, SIZE - 1);
    
    printf("Ta-da! Here are the sorted numbers:\n");
    print_array(arr, SIZE);
    
    return 0;
}