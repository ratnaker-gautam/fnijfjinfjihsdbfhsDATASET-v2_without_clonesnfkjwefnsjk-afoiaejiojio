//Falcon2-11B DATASET v1.0 Category: Greedy Algorithms ; Style: inquisitive
#include <stdio.h>

int min_heapify(int arr[], int i, int n)
{
    int left = 2*i + 1;
    int right = 2*i + 2;
    int smallest = i;
    
    if(left < n && arr[left] < arr[smallest])
        smallest = left;
    
    if(right < n && arr[right] < arr[smallest])
        smallest = right;
    
    if(smallest!= i)
    {
        int temp = arr[i];
        arr[i] = arr[smallest];
        arr[smallest] = temp;
        
        min_heapify(arr, smallest, n);
    }
    
    return smallest;
}

void build_min_heap(int arr[], int n)
{
    for(int i = (n/2)-1; i>=0; i--)
        min_heapify(arr, i, n);
}

void heapsort(int arr[], int n)
{
    build_min_heap(arr, n);
    
    for(int i=n-1; i>0; i--)
    {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        
        min_heapify(arr, 0, i);
    }
}

int main()
{
    int arr[] = {10, 6, 8, 9, 7, 5, 3, 1, 4, 2};
    int n = sizeof(arr)/sizeof(arr[0]);
    
    printf("Given array is : ");
    for(int i=0; i<n; i++)
        printf("%d ", arr[i]);
    printf("\n");
    
    heapsort(arr, n);
    
    printf("Sorted array is : ");
    for(int i=0; i<n; i++)
        printf("%d ", arr[i]);
    printf("\n");
    
    return 0;
}