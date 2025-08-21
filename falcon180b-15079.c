//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_THREADS 4

typedef struct point {
    double x, y;
} Point;

typedef struct thread_data {
    int thread_id;
    Point *points;
    int num_points;
} ThreadData;

void *thread_function(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int thread_id = data->thread_id;
    Point *points = data->points;
    int num_points = data->num_points;

    for (int i = thread_id * num_points / NUM_THREADS; i < (thread_id + 1) * num_points / NUM_THREADS; i++) {
        points[i].x = sin(i * M_PI / num_points);
        points[i].y = cos(i * M_PI / num_points);
    }

    return NULL;
}

int main() {
    int num_points = 1000000;
    Point *points = malloc(num_points * sizeof(Point));

    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i;
        data[i].points = points;
        data[i].num_points = num_points;

        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < num_points; i++) {
        printf("%f, %f\n", points[i].x, points[i].y);
    }

    free(points);

    return 0;
}