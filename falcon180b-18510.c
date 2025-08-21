//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define RANGE 1000000

#define MIN_VALUE 0
#define MAX_VALUE 999999

int compare(const void *a, const void *b) {
    int x = *(int*)a;
    int y = *(int*)b;
    return (x - y);
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void create_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % RANGE + MIN_VALUE;
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucket_sort(int arr[], int size) {
    int bucket[RANGE];
    int count[RANGE] = {0};

    for (int i = 0; i < size; i++) {
        int index = (arr[i] - MIN_VALUE) / (MAX_VALUE - MIN_VALUE) * RANGE;
        bucket[index] = arr[i];
        count[index]++;
    }

    int index = 0;
    for (int i = 0; i < RANGE; i++) {
        for (int j = 0; j < count[i]; j++) {
            arr[index++] = bucket[i];
        }
    }
}

int main() {
    int size = MAX_SIZE;
    int arr[MAX_SIZE];

    create_array(arr, size);
    print_array(arr, size);

    bucket_sort(arr, size);
    print_array(arr, size);

    return 0;
}