//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 100000
#define M 100

struct task {
    int id;
    int start;
    int end;
    int status;
};

struct task tasks[N];
int ntasks = 0;

void init() {
    int i;
    for (i = 0; i < N; i++) {
        tasks[i].id = i;
        tasks[i].start = i * 100;
        tasks[i].end = (i + 1) * 100;
        tasks[i].status = 0;
    }
}

void run(int i) {
    int j;
    for (j = tasks[i].start; j < tasks[i].end; j += 10) {
        tasks[i].status = (j % 2) ? 1 : 0;
    }
}

void check(int i) {
    int j;
    for (j = tasks[i].start; j < tasks[i].end; j += 10) {
        if (tasks[i].status != (j % 2)) {
            printf("Error at position %d\n", j);
            return;
        }
    }
    printf("Task %d completed successfully\n", tasks[i].id);
}

int main() {
    init();

    for (int i = 0; i < M; i++) {
        run(ntasks % N);
        ntasks++;
    }

    for (int i = 0; i < N; i++) {
        check(i);
    }

    return 0;
}