//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 5
#define PI 3.14159265359

typedef struct {
    int id;
    double x, y;
} Point;

void *runner(void *arg) {
    Point *p = (Point *) arg;
    double radius = 50.0 / NUM_THREADS;
    int iterations = 100000;

    for (int i = 0; i < iterations; i++) {
        double theta = 2 * PI * i / iterations;
        double x = p->x + radius * cos(theta);
        double y = p->y + radius * sin(theta);

        if (x * x + y * y <= radius * radius) {
            printf("Thread %d found a point inside the circle at (%lf, %lf)\n", p->id, x, y);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    Point points[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        points[i].id = i;
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &points[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}