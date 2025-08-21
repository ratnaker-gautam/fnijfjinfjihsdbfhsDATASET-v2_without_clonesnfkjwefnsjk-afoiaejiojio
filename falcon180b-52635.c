//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000
#define M 100

int A[N], B[N], C[N];
int P[M], Q[M];

void merge(int low, int mid, int high) {
    int i, j, k;
    for (i = low; i <= high; i++) {
        P[i] = A[i];
    }
    for (i = low; i <= mid; i++) {
        Q[i] = B[i];
    }
    i = low;
    j = mid + 1;
    k = low;
    while (i <= mid && j <= high) {
        if (P[i] <= Q[j]) {
            C[k] = P[i];
            i++;
        } else {
            C[k] = Q[j];
            j++;
        }
        k++;
    }
    while (i <= mid) {
        C[k] = P[i];
        i++;
        k++;
    }
    while (j <= high) {
        C[k] = Q[j];
        j++;
        k++;
    }
}

void merge_sort(int low, int high) {
    int mid;
    if (low < high) {
        mid = low + (high - low) / 2;
        merge_sort(low, mid);
        merge_sort(mid + 1, high);
        merge(low, mid, high);
    }
}

int main() {
    int i;
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        A[i] = rand() % 100;
    }
    for (i = 0; i < N; i++) {
        B[i] = rand() % 100;
    }
    merge_sort(0, N - 1);
    printf("Sorted array: ");
    for (i = 0; i < N; i++) {
        printf("%d ", C[i]);
    }
    printf("\n");
    return 0;
}