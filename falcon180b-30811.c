//Falcon-180B DATASET v1.0 Category: Educational ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <assert.h>
#include <limits.h>
#include <float.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>
#include <stdbool.h>

#define _XOPEN_SOURCE 700
#define _POSIX_C_SOURCE 200809L
#define _GNU_SOURCE

#define NANOSEC 1000000000

typedef struct {
    int count;
    int capacity;
    int *array;
} Vector;

Vector createVector(int capacity) {
    Vector v = {0, capacity, malloc(capacity * sizeof(int))};
    if (v.array == NULL) {
        fprintf(stderr, "Memory Error\n");
        exit(1);
    }
    return v;
}

void destroyVector(Vector *v) {
    free(v->array);
    v->array = NULL;
    v->count = 0;
    v->capacity = 0;
}

void push(Vector *v, int x) {
    if (v->count == v->capacity) {
        v->capacity *= 2;
        v->array = realloc(v->array, v->capacity * sizeof(int));
    }
    v->array[v->count++] = x;
}

int pop(Vector *v) {
    if (v->count == 0) {
        return -1;
    }
    return v->array[--v->count];
}

int main() {
    Vector v = createVector(10);
    push(&v, 1);
    push(&v, 2);
    push(&v, 3);
    push(&v, 4);
    push(&v, 5);
    push(&v, 6);
    push(&v, 7);
    push(&v, 8);
    push(&v, 9);
    push(&v, 10);

    int x;

    while ((x = pop(&v))!= -1) {
        printf("%d ", x);
    }

    destroyVector(&v);
    return 0;
}