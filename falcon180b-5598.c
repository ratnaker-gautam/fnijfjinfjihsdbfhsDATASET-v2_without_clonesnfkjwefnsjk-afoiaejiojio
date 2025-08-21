//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_THREADS 100

typedef struct {
    int row;
    int col;
    int value;
} Cell;

Cell matrix[MAX_ROWS][MAX_COLS];

void init_matrix(int rows, int cols) {
    srand(time(NULL));
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j].value = rand() % 100;
        }
    }
}

void print_matrix() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", matrix[i][j].value);
        }
        printf("\n");
    }
}

void *thread_func(void *param) {
    int thread_id = *(int *) param;
    int start_row = thread_id * MAX_ROWS / MAX_THREADS;
    int end_row = (thread_id + 1) * MAX_ROWS / MAX_THREADS - 1;

    for (int i = start_row; i <= end_row; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            matrix[i][j].value *= 2;
        }
    }

    return NULL;
}

int main() {
    int rows, cols;
    scanf("%d %d", &rows, &cols);

    if (rows > MAX_ROWS || cols > MAX_COLS) {
        printf("Error: Matrix dimensions exceed limit.\n");
        return 1;
    }

    init_matrix(rows, cols);
    print_matrix();

    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_matrix();

    return 0;
}