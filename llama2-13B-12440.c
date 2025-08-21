//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>

#define N 1000
#define M 100

typedef struct {
    int id;
    char name[20];
} person_t;

void init_data(person_t* arr) {
    for (int i = 0; i < N; i++) {
        person_t p;
        p.id = i;
        strcpy(p.name, "Person ");
        strcat(p.name, (i % 2) ? "A" : "B");
        arr[i] = p;
    }
}

void benchmark(person_t* arr, int size) {
    clock_t start, end;
    double elapsed;

    start = clock();
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < size; j++) {
            if (arr[j].id % 2 == 0) {
                arr[j].name[10] = 'A';
            } else {
                arr[j].name[10] = 'B';
            }
        }
    }
    end = clock();
    elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Benchmarking completed in %f seconds\n", elapsed);
}

int main() {
    person_t arr[N];
    init_data(arr);

    benchmark(arr, N);

    return 0;
}