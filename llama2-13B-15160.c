//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 10000
#define M 100

void init_arrays(int arr[N][M]);
void bench_ops(int arr[N][M], int op);
void print_results(int arr[N][M]);

int main() {
    int arr[N][M];
    init_arrays(arr);

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            bench_ops(arr, i);
        }
    }

    print_results(arr);
    return 0;
}

void init_arrays(int arr[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            arr[i][j] = i * j;
        }
    }
}

void bench_ops(int arr[N][M], int op) {
    clock_t start, end;
    double diff;

    switch (op) {
        case 1:
            start = clock();
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < M; j++) {
                    arr[i][j] = arr[i][j] + 1;
                }
            }
            end = clock();
            diff = (end - start) / CLOCKS_PER_SEC;
            printf("Operation %d took %f seconds\n", op, diff);
            break;
        case 2:
            start = clock();
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < M; j++) {
                    arr[i][j] = arr[i][j] * 2;
                }
            }
            end = clock();
            diff = (end - start) / CLOCKS_PER_SEC;
            printf("Operation %d took %f seconds\n", op, diff);
            break;
        case 3:
            start = clock();
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < M; j++) {
                    arr[i][j] = arr[i][j] / 2;
                }
            }
            end = clock();
            diff = (end - start) / CLOCKS_PER_SEC;
            printf("Operation %d took %f seconds\n", op, diff);
            break;
        default:
            printf("Invalid operation %d\n", op);
            return;
    }
}

void print_results(int arr[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}