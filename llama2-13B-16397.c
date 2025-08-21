//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 10000

struct my_struct {
    int a;
    double b;
    char c[10];
};

int main() {
    struct my_struct arr[N];
    int i;

    for (i = 0; i < N; i++) {
        arr[i].a = i % 2 == 0 ? 1 : 2;
        arr[i].b = (double)i / 10.0;
        strcpy(arr[i].c, "hello");
    }

    clock_t start, end;
    double elapsed;

    start = clock();
    for (i = 0; i < N; i++) {
        arr[i].a *= 2;
    }
    end = clock();
    elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Multiplication took %f seconds\n", elapsed);

    start = clock();
    for (i = 0; i < N; i++) {
        arr[i].b += 0.1;
    }
    end = clock();
    elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Addition took %f seconds\n", elapsed);

    start = clock();
    for (i = 0; i < N; i++) {
        strcat(arr[i].c, " world");
    }
    end = clock();
    elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Concatenation took %f seconds\n", elapsed);

    return 0;
}