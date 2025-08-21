//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define N 1000000

int a[N];

void init() {
    for (int i = 0; i < N; i++) {
        a[i] = i;
    }
}

void print_array() {
    for (int i = 0; i < N; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

void quicksort(int lo, int hi) {
    int i = lo, j = hi;
    int pivot = a[(lo + hi) / 2];

    while (i <= j) {
        while (a[i] > pivot) {
            i++;
        }
        while (a[j] < pivot) {
            j--;
        }
        if (i <= j) {
            int temp = a[i];
            a[i] = a[j];
            a[j] = temp;
            i++;
            j--;
        }
    }

    if (lo < j) {
        quicksort(lo, j);
    }

    if (i < hi) {
        quicksort(i, hi);
    }
}

int main() {
    init();
    quicksort(0, N - 1);
    print_array();
    return 0;
}