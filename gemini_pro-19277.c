//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N (1 << 12)

int queue[N];
int head, tail;

void enqueue(int val) {
    queue[head++] = val;
    head %= N;
}

int dequeue() {
    int val = queue[tail++];
    tail %= N;
    return val;
}

int main() {
    int i, j, k, l;
    int m, n, o, p;
    int a[N], b[N], c[N];

    head = tail = 0;

    for (i = 0; i < N; i++) {
        a[i] = rand();
    }

    for (i = 0; i < N; i++) {
        enqueue(a[i]);
    }

    for (i = 0; i < N; i++) {
        b[i] = dequeue();
    }

    for (i = 0; i < N; i++) {
        if (a[i] != b[i]) {
            printf("Queue not working correctly!\n");
            return 1;
        }
    }

    for (i = 0; i < N; i++) {
        enqueue(a[i]);
        enqueue(a[i]);
    }

    for (i = 0; i < N; i++) {
        c[i] = dequeue();
        c[i] += dequeue();
    }

    for (i = 0; i < N; i++) {
        if (c[i] != a[i] * 2) {
            printf("Queue not working correctly!\n");
            return 1;
        }
    }

    printf("Queue working correctly!\n");

    return 0;
}