//Falcon2-11B DATASET v1.0 Category: Sorting ; Style: expert-level
#include <stdio.h> 

// Function to swap two elements 
void swap(int *xp, int *yp) 
{ 
    int temp = *xp; 
    *xp = *yp; 
    *yp = temp; 
} 

// Function to sort an array of n integers 
void bubble_sort(int arr[], int n) 
{ 
    int i, j; 
    for (i = 0; i < n-1; i++) 
    { 
        for (j = 0; j < n-i-1; j++) 
        { 
            if (arr[j] > arr[j+1]) 
            { 
                swap(&arr[j], &arr[j+1]); 
            } 
        } 
    } 
} 

// Function to print an array of n integers 
void printArray(int arr[], int n) 
{ 
    int i; 
    for (i = 0; i < n; i++) 
        printf("%d ", arr[i]); 
    printf("\n"); 
} 

// Driver program to test above functions 
int main() 
{ 
    int arr[] = {64, 34, 25, 12, 22, 11, 90}; 
    int n = sizeof(arr)/sizeof(arr[0]); 

    // Sorting the array using bubble sort 
    bubble_sort(arr, n); 

    // Printing the sorted array 
    printf("Sorted array: \n"); 
    printArray(arr, n); 

    return 0; 
}