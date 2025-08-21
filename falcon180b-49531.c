//Falcon-180B DATASET v1.0 Category: Sorting ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <time.h>

typedef struct {
    int *array;
    int left;
    int right;
} thread_data;

void *merge_sort(void *arg) {
    thread_data *data = (thread_data *) arg;
    int *array = data->array;
    int left = data->left;
    int right = data->right;
    int i, j, k;
    int mid;
    int n = right - left + 1;
    int *temp = malloc(n * sizeof(int));

    if (left < right) {
        mid = left + (right - left) / 2;
        pthread_t thread1, thread2;

        pthread_create(&thread1, NULL, merge_sort, (void *) &(data->array[left]));
        pthread_create(&thread2, NULL, merge_sort, (void *) &(data->array[mid + 1]));

        pthread_join(thread1, NULL);
        pthread_join(thread2, NULL);

        merge(array, left, mid, right);
    }

    return NULL;
}

void merge(int *array, int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *temp1 = malloc(n1 * sizeof(int));
    int *temp2 = malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++) {
        temp1[i] = array[left + i];
    }

    for (j = 0; j < n2; j++) {
        temp2[j] = array[mid + 1 + j];
    }

    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2) {
        if (temp1[i] <= temp2[j]) {
            array[k] = temp1[i];
            i++;
        } else {
            array[k] = temp2[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        array[k] = temp1[i];
        i++;
        k++;
    }

    while (j < n2) {
        array[k] = temp2[j];
        j++;
        k++;
    }

    free(temp1);
    free(temp2);
}

int main() {
    int n, i;
    int *array;
    pthread_t threads[100];
    thread_data data[100];

    printf("Enter the size of the array: ");
    scanf("%d", &n);

    array = malloc(n * sizeof(int));

    for (i = 0; i < n; i++) {
        array[i] = rand() % n;
    }

    printf("Original array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    for (i = 0; i < n; i++) {
        data[i].array = array;
        data[i].left = i;
        data[i].right = i + 1;
        pthread_create(&threads[i], NULL, merge_sort, (void *) &data[i]);
    }

    for (i = 0; i < n; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Sorted array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}