//Falcon2-11B DATASET v1.0 Category: Searching algorithm ; Style: detailed
#include <stdio.h>

// Function to search for an element in a sorted array
int search(int arr[], int n, int x)
{
    int low = 0, high = n-1;
    int mid;
    
    // If array is empty, return -1
    if (n == 0)
        return -1;
    
    // If the array has one element, check if it is equal to the search key
    if (n == 1)
        return (arr[0] == x)? 0 : -1;
    
    // If the array has more than one element
    while (low <= high)
    {
        mid = (low + high) / 2;
        
        if (arr[mid] == x)
            return mid;
        
        // If the search key is less than the middle element
        if (arr[mid] > x)
            high = mid - 1;
        
        // If the search key is greater than the middle element
        else
            low = mid + 1;
    }
    
    // If the search key is not present in the array
    return -1;
}

int main()
{
    int arr[] = {1, 3, 5, 7, 9, 11, 13};
    int n = sizeof(arr)/sizeof(arr[0]);
    int x = 7;
    
    int index = search(arr, n, x);
    
    if (index == -1)
        printf("Element is not present in the array\n");
    else
        printf("Element is present at index %d\n", index);
    
    return 0;
}