//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Function to sort an array using bubble sort
void bubbleSort(int arr[], int n) 
{ 
    int i, j; 
    for (i = 0; i < n-1; i++)       // Last iteration will be done automatically
    { 
        for (j = 0; j < n-i-1; j++)  // Change 'n-i-1' to 'n-1' for last iteration too
        { 
            if (arr[j] > arr[j+1]) 
            { 
                int temp = arr[j]; 
                arr[j] = arr[j+1]; 
                arr[j+1] = temp; 
            } 
        } 
    } 
} 

// Function to cluster elements of an array based on a specific criteria
void cluster(int arr[], int n) 
{ 
    // Sort the array using bubble sort
    bubbleSort(arr, n);
    
    // Create an empty array to store the results of the sorting algorithm
    int clusteredArr[n];
    
    // Perform the bubble sort
    for (int i = 0; i < n-1; i++) 
    { 
        // Compare adjacent elements and swap them if they are in the wrong order
        for (int j = 0; j < n-i-1; j++) 
        { 
            if (arr[j] > arr[j+1]) 
            { 
                int temp = arr[j]; 
                arr[j] = arr[j+1]; 
                arr[j+1] = temp; 
            } 
        } 
    }
    
    // Move the largest element to the end of the array
    int largest = 0; 
    for (int i = 0; i < n; i++) 
    { 
        if (arr[i] > largest) 
            largest = arr[i]; 
    } 
    int index = 0; 
    for (int i = 0; i < n; i++) 
    { 
        if (arr[i] == largest) 
        { 
            index = i; 
            break; 
        } 
    } 
    for (int i = index; i < n; i++) 
    { 
        arr[i] = arr[i+1]; 
    } 
    arr[n-1] = largest; 
    
    // Create an empty array to store the results of the sorting algorithm
    clusteredArr[0] = arr[0]; 
    
    // Perform the bubble sort
    for (int i = 1; i < n; i++) 
    { 
        // Compare adjacent elements and swap them if they are in the wrong order
        for (int j = 0; j < n-i-1; j++) 
        { 
            if (arr[j] > arr[j+1]) 
            { 
                int temp = arr[j]; 
                arr[j] = arr[j+1]; 
                arr[j+1] = temp; 
            } 
        } 
    } 
    
    // Move the smallest element to the end of the array
    largest = 0; 
    for (int i = 0; i < n; i++) 
    { 
        if (arr[i] < largest) 
            largest = arr[i]; 
    } 
    index = 0; 
    for (int i = 0; i < n; i++) 
    { 
        if (arr[i] == largest) 
        { 
            index = i; 
            break; 
        } 
    } 
    for (int i = index; i < n; i++) 
    { 
        arr[i] = arr[i+1]; 
    } 
    arr[n-1] = largest; 
    
    // Print the results
    printf("Sorted array: "); 
    for (int i = 0; i < n; i++) 
    { 
        printf("%d ", arr[i]); 
    } 
    printf("\n"); 
    
    // Print the clustered array
    printf("Clustered array: "); 
    for (int i = 0; i < n; i++) 
    { 
        printf("%d ", clusteredArr[i]); 
    } 
    printf("\n"); 
} 

int main() 
{ 
    // Generate an array of random numbers
    int arr[100]; 
    for (int i = 0; i < 100; i++) 
    { 
        arr[i] = rand() % 100; 
    } 
    
    // Call the cluster function
    cluster(arr, 100); 
    
    return 0; 
}