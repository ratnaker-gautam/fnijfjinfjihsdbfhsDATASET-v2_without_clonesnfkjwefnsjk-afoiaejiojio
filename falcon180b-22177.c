//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: retro
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX 100

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void bucketsort(int arr[], int n) {
    int i, j, k, count[MAX] = {0};
    int bucket[MAX];

    for(i=0; i<n; i++) {
        k = arr[i] / 10;
        count[k]++;
    }

    for(i=0; i<MAX; i++) {
        if(count[i] > 0) {
            bucket[i] = i*10;
        }
    }

    for(i=0; i<n; i++) {
        k = arr[i] / 10;
        j = k + count[k];
        arr[j] = arr[i];
        count[k]--;
    }

    for(i=0; i<n; i++) {
        arr[i] = bucket[arr[i] / 10];
    }
}

void printarray(int arr[], int n) {
    int i;
    for(i=0; i<n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int i, n;
    int arr[MAX];

    srand(time(0));

    for(i=0; i<MAX; i++) {
        arr[i] = rand() % 100;
    }

    printf("Unsorted Array:\n");
    printarray(arr, MAX);

    bucketsort(arr, MAX);

    printf("Sorted Array:\n");
    printarray(arr, MAX);

    return 0;
}