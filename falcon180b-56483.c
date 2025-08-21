//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8
#define PI 3.14159265358979323846

typedef struct {
    int id;
    int start;
    int end;
} thread_data;

void *runner(void *param) {
    thread_data *data = (thread_data *) param;
    int id = data->id;
    int start = data->start;
    int end = data->end;

    double x, y, z;
    for (int i = start; i < end; i++) {
        x = (double) i / (double) MAX_SIZE;
        y = sin(2 * PI * x);
        z = cos(2 * PI * x);
        printf("%d: %.6f %.6f\n", id, y, z);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    srand(time(NULL));

    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].start = i * MAX_SIZE / MAX_THREADS;
        data[i].end = (i + 1) * MAX_SIZE / MAX_THREADS;
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}