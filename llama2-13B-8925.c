//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 52

void sort_array(int arr[], int low, int high) {
    int mid = (low + high) / 2;
    if (low > high) {
        return;
    }

    // insertion sort, we'll do it in a creative way!
    for (int i = low; i <= high; i++) {
        int current = arr[i];
        int j = i - 1;

        while (j >= low && current < arr[j]) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = current;
    }

    if (low < mid) {
        sort_array(arr, low, mid);
    }
    if (mid < high) {
        sort_array(arr, mid, high);
    }
}

int main() {
    int arr[MAGIC_NUMBER] = {4, 2, 7, 1, 3, 6, 5};
    int n = sizeof(arr) / sizeof(arr[0]);

    // let's shuffle the array a bit
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    // now, let's sort it!
    sort_array(arr, 0, n - 1);

    // print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}