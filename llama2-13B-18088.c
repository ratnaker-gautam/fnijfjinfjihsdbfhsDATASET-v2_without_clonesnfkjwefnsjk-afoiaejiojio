//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/resource.h>

#define N 1000

struct my_struct {
    int a;
    int b;
    int c;
};

void* my_malloc(size_t size) {
    void* p = malloc(size);
    if (p == NULL) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }
    return p;
}

void my_free(void* p) {
    free(p);
}

int main() {
    clock_t start, end;
    struct my_struct* arr;

    srand(time(NULL));

    start = clock();
    arr = (struct my_struct*)my_malloc(N * sizeof(struct my_struct));
    for (int i = 0; i < N; i++) {
        arr[i].a = rand() % 10;
        arr[i].b = rand() % 10;
        arr[i].c = rand() % 10;
    }

    end = clock();
    printf("Allocated memory: %zu bytes\n", sizeof(struct my_struct) * N);
    printf("Time taken: %fs\n", (double)(end - start) / CLOCKS_PER_SEC);

    for (int i = 0; i < N; i++) {
        my_free(arr[i].a);
        my_free(arr[i].b);
        my_free(arr[i].c);
    }
    my_free(arr);

    return 0;
}