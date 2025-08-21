//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define V 9

// A utility function to find the vertex number of the parent of a vertex
int parent(int v) {
    if (v == 0)
        return -1;
    return (v - 1) / 2;
}

// A utility function to find the left child of a vertex
int leftChild(int v) {
    return 2 * v + 1;
}

// A utility function to find the right child of a vertex
int rightChild(int v) {
    return 2 * v + 2;
}

// A utility function to swap two elements
void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

// A utility function to heapify a subtree rooted with node i which is
// an index in the heap. n is the number of vertices in the heap
void heapify(int arr[], int n, int i) {
    int largest = i;
    int l = leftChild(i);
    int r = rightChild(i);

    // If left child is larger than root
    if (l < n && arr[l] > arr[largest])
        largest = l;

    // If right child is larger than largest so far
    if (r < n && arr[r] > arr[largest])
        largest = r;

    // If largest is not root
    if (largest!= i) {
        swap(&arr[i], &arr[largest]);

        // Recursively heapify the affected subtree
        heapify(arr, n, largest);
    }
}

// The main function that builds heap (rearrange array)
void buildHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
}

// The main function that performs heap sort
void heapSort(int arr[], int n) {
    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}

// Function to print an array
void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Driver program to test above functions
int main() {
    int arr[] = { 12, 11, 13, 5, 6, 7 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Given array is \n");
    printArray(arr, n);

    buildHeap(arr, n);
    printf("Sorted array is \n");
    printArray(arr, n);

    return 0;
}