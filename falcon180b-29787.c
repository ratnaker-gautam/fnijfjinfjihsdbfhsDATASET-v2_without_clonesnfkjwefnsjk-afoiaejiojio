//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_VALUE 1000000

int main() {
    int i, j, n, *array, max_value;
    double start_time, end_time;

    srand(time(NULL));
    n = rand() % MAX_SIZE + 1;
    array = (int*) malloc(n * sizeof(int));

    printf("Enter the maximum value: ");
    scanf("%d", &max_value);

    for (i = 0; i < n; i++) {
        array[i] = rand() % max_value;
    }

    start_time = clock();
    bucket_sort(array, n, max_value);
    end_time = clock();

    printf("Sorted array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    printf("Execution time: %.6f seconds\n", (double) (end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}

void bucket_sort(int* array, int n, int max_value) {
    int i, j, count[MAX_VALUE + 1] = {0};
    int* temp_array = (int*) malloc(n * sizeof(int));

    for (i = 0; i < n; i++) {
        count[(int) (array[i] * (MAX_VALUE / max_value))]++;
    }

    for (i = 1; i < MAX_VALUE + 1; i++) {
        count[i] += count[i - 1];
    }

    for (i = n - 1; i >= 0; i--) {
        temp_array[--count[(int) (array[i] * (MAX_VALUE / max_value))]] = array[i];
    }

    for (i = 0; i < n; i++) {
        array[i] = temp_array[i];
    }

    free(temp_array);
}