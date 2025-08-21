//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
    char key[10];
} Data;

void generate_keys(Data arr[], int size) {
    for (int i = 0; i < size; i++) {
        sprintf(arr[i].key, "%d", arr[i].value);
    }
}

int compare(const void *a, const void *b) {
    Data *x = (Data *) a;
    Data *y = (Data *) b;
    return strcmp(x->key, y->key);
}

void swap(Data arr[], int i, int j) {
    Data temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

void bubble_sort_on_key(Data arr[], int size) {
    generate_keys(arr, size);
    qsort(arr, size, sizeof(Data), compare);
    for (int i = 0; i < size; i++) {
        arr[i].value = atoi(arr[i].key);
    }
}

void print_array(Data arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("Element %d: Value = %d, Key = %s\n", i, arr[i].value, arr[i].key);
    }
}

int main() {
    Data arr[MAX];
    srand(time(NULL));
    for (int i = 0; i < MAX; i++) {
        arr[i].value = rand() % 100;
    }
    bubble_sort_on_key(arr, MAX);
    print_array(arr, MAX);
    return 0;
}