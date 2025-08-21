//Falcon-180B DATASET v1.0 Category: Recursive ; Style: satisfied
#include<stdio.h>
#include<stdlib.h>

void merge_sort(int arr[], int start, int end){
    int mid = start + (end - start) / 2;
    if(start < mid){
        merge_sort(arr, start, mid);
    }
    if(mid < end){
        merge_sort(arr, mid + 1, end);
    }
    merge(arr, start, mid, end);
}

void merge(int arr[], int start, int mid, int end){
    int i, j, k;
    int n1 = mid - start + 1;
    int n2 = end - mid;
    int L[n1], R[n2];

    for(i = 0; i < n1; i++){
        L[i] = arr[start + i];
    }
    for(j = 0; j < n2; j++){
        R[j] = arr[mid + 1 + j];
    }

    i = 0;
    j = 0;
    k = start;

    while(i < n1 && j < n2){
        if(L[i] <= R[j]){
            arr[k] = L[i];
            i++;
        }
        else{
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while(i < n1){
        arr[k] = L[i];
        i++;
        k++;
    }

    while(j < n2){
        arr[k] = R[j];
        j++;
        k++;
    }
}

int main(){
    int arr[] = {12, 11, 13, 5, 6, 7};
    int n = sizeof(arr)/sizeof(arr[0]);

    printf("Given array is \n");
    for(int i=0; i<n; i++){
        printf("%d ", arr[i]);
    }

    merge_sort(arr, 0, n-1);

    printf("\nSorted array is \n");
    for(int i=0; i<n; i++){
        printf("%d ", arr[i]);
    }

    return 0;
}