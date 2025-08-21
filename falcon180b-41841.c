//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DATA 1000

typedef struct {
    int id;
    double x, y;
} Data;

void swap(Data* a, Data* b) {
    Data temp = *a;
    *a = *b;
    *b = temp;
}

int compare(const void* a, const void* b) {
    const Data* data_a = (const Data*)a;
    const Data* data_b = (const Data*)b;
    if (data_a->x < data_b->x) {
        return -1;
    } else if (data_a->x > data_b->x) {
        return 1;
    } else {
        return 0;
    }
}

int partition(Data* data, int left, int right, int pivot_index) {
    Data pivot = data[pivot_index];
    swap(&data[pivot_index], &data[right]);
    int store_index = left;
    for (int i = left; i < right; i++) {
        if (data[i].x < pivot.x) {
            swap(&data[i], &data[store_index]);
            store_index++;
        }
    }
    swap(&data[store_index], &data[right]);
    return store_index;
}

void quick_sort(Data* data, int left, int right) {
    if (left >= right) {
        return;
    }
    int pivot_index = left + rand() % (right - left + 1);
    pivot_index = partition(data, left, right, pivot_index);
    quick_sort(data, left, pivot_index - 1);
    quick_sort(data, pivot_index + 1, right);
}

void print_data(Data* data, int n) {
    for (int i = 0; i < n; i++) {
        printf("ID: %d, (%.2f, %.2f)\n", data[i].id, data[i].x, data[i].y);
    }
}

int main() {
    srand(time(NULL));
    Data data[MAX_DATA];
    int n = 0;
    while (n < MAX_DATA && scanf("%d %.2f %.2f", &data[n].id, &data[n].x, &data[n].y) == 3) {
        n++;
    }
    quick_sort(data, 0, n - 1);
    printf("Sorted data:\n");
    print_data(data, n);
    return 0;
}