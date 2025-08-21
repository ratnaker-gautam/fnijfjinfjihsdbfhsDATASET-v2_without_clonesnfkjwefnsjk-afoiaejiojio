//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000
#define M 100000

int arr[N];
int sorted_arr[N];

void generate_random_array(int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;
    }
}

void merge_sort(int l, int r) {
    if (l >= r) {
        return;
    }
    int m = l + (r - l) / 2;
    merge_sort(l, m);
    merge_sort(m + 1, r);
    merge(l, m, r);
}

void merge(int l, int m, int r) {
    int i = l, j = m + 1, k = 0;
    int temp[M];
    while (i <= m && j <= r) {
        if (arr[i] <= arr[j]) {
            sorted_arr[k++] = arr[i++];
        } else {
            sorted_arr[k++] = arr[j++];
        }
    }
    while (i <= m) {
        sorted_arr[k++] = arr[i++];
    }
    while (j <= r) {
        sorted_arr[k++] = arr[j++];
    }
    for (int p = l; p <= r; p++) {
        arr[p] = sorted_arr[p];
    }
}

int main() {
    generate_random_array(N);
    printf("Before sorting:\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", arr[i]);
    }
    merge_sort(0, N - 1);
    printf("\nAfter sorting:\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", sorted_arr[i]);
    }
    return 0;
}