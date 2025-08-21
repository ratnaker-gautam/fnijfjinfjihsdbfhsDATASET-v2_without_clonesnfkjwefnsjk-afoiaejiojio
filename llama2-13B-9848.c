//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100
#define SWAP_CHAR(a, b) do { char temp = a; a = b; b = temp; } while (0)

void sort_array(char arr[MAX_ARRAY_SIZE], int low, int high) {
    int i, j, mid;
    char temp;

    if (low < high) {
        mid = (low + high) / 2;
        sort_array(arr, low, mid);
        sort_array(arr, mid + 1, high);
        merge(arr, low, mid, high);
    }
}

void merge(char arr[MAX_ARRAY_SIZE], int low, int mid, int high) {
    int i, j, k;
    char temp;

    i = low;
    j = mid + 1;
    k = 0;

    while (i <= mid && j <= high) {
        if (arr[i] <= arr[j]) {
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
        } else {
            temp = arr[j];
            arr[j] = arr[i];
            arr[i] = temp;
            j++;
        }
    }

    while (i <= mid) {
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
        i++;
    }

    while (j <= high) {
        temp = arr[j];
        arr[j] = arr[i];
        arr[i] = temp;
        i++;
    }
}

int main() {
    char arr[MAX_ARRAY_SIZE];
    int i, n;
    clock_t start, end;

    printf("Enter a list of words: ");
    scanf("%s", arr);
    n = strlen(arr);

    start = clock();
    sort_array(arr, 0, n - 1);
    end = clock();

    printf("Sorted list of words: ");
    printf("%s\n", arr);

    return 0;
}