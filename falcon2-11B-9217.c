//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int value;
    int count;
} Item;

void sort(int n, Item* items, int buckets) {
    for (int i = 0; i < buckets; i++) {
        items[i].count = 0;
    }
    int max_value = 0;
    for (int i = 0; i < n; i++) {
        max_value = items[i].value > max_value? items[i].value : max_value;
    }
    max_value++;
    int bucket_size = ceil(n * 1.0 / buckets);
    int* bucket_count = (int*)malloc(buckets * sizeof(int));
    for (int i = 0; i < buckets; i++) {
        bucket_count[i] = 0;
    }
    for (int i = 0; i < n; i++) {
        int bucket_index = (int)ceil((double)items[i].value / max_value) - 1;
        if (bucket_count[bucket_index] >= bucket_size) {
            bucket_count[bucket_index] -= bucket_size;
            for (int j = 0; j < bucket_size; j++) {
                int tmp_value = items[i].value * (j + 1) + items[i].value - bucket_size;
                items[i].value = tmp_value;
                bucket_count[bucket_index]++;
            }
        } else {
            items[i].count++;
            bucket_count[bucket_index]++;
        }
    }
    for (int i = 0; i < buckets; i++) {
        for (int j = 0; j < bucket_count[i]; j++) {
            int tmp_value = items[j].value * (j + 1) + items[j].value - bucket_size;
            items[j].value = tmp_value;
        }
    }
    for (int i = 0; i < n; i++) {
        int tmp_value = items[i].value * (i + 1) + items[i].value - bucket_size;
        items[i].value = tmp_value;
    }
    for (int i = 0; i < n; i++) {
        printf("%d ", items[i].value);
    }
    printf("\n");
    free(bucket_count);
}

int main() {
    int n = 10;
    Item items[n];
    for (int i = 0; i < n; i++) {
        items[i].value = rand() % 100;
        items[i].count = 1;
    }
    int buckets = 4;
    sort(n, items, buckets);
    return 0;
}