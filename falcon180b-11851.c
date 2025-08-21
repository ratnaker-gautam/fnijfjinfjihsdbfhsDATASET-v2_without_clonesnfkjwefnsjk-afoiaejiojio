//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

//Function prototypes
void left_rotate(int arr[], int n, int d);
void right_rotate(int arr[], int n, int d);
void print_array(int arr[], int size);

int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7};
    int n = sizeof(arr)/sizeof(arr[0]);
    int d = 3;

    printf("Before left rotation:\n");
    print_array(arr, n);

    left_rotate(arr, n, d);

    printf("\nAfter left rotation:\n");
    print_array(arr, n);

    printf("\nBefore right rotation:\n");
    print_array(arr, n);

    right_rotate(arr, n, d);

    printf("\nAfter right rotation:\n");
    print_array(arr, n);

    return 0;
}

void left_rotate(int arr[], int n, int d) {
    int i, temp;
    for(i=0; i<d-1; i++) {
        temp = arr[i];
        arr[i] = arr[i+1];
        arr[i+1] = temp;
    }
    for(i=d-1; i<n-1; i++) {
        temp = arr[i];
        arr[i] = arr[i+1];
        arr[i+1] = temp;
    }
}

void right_rotate(int arr[], int n, int d) {
    int i, temp;
    for(i=n-1; i>d-1; i--) {
        temp = arr[i];
        arr[i] = arr[i-1];
        arr[i-1] = temp;
    }
    for(i=d-1; i<n-1; i++) {
        temp = arr[i];
        arr[i] = arr[i+1];
        arr[i+1] = temp;
    }
}

void print_array(int arr[], int size) {
    int i;
    for(i=0; i<size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}