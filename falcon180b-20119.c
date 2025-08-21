//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

int a[SIZE], b[SIZE], c[SIZE];

void init(void) {
    int i;
    for(i = 0; i < SIZE; ++i) {
        a[i] = rand() % 10;
        b[i] = rand() % 10;
    }
}

void add(void) {
    int i;
    for(i = 0; i < SIZE; ++i) {
        c[i] = a[i] + b[i];
    }
}

void print(void) {
    int i;
    for(i = 0; i < SIZE; ++i) {
        printf("%d ", c[i]);
    }
    printf("\n");
}

int main(int argc, char** argv) {
    int i;
    clock_t start, end;

    srand(time(NULL));
    init();

    start = clock();
    for(i = 0; i < 100; ++i) {
        add();
    }
    end = clock();

    printf("Time taken: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    print();

    return 0;
}