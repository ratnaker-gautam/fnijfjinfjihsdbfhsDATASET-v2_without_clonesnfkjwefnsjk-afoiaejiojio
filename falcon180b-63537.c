//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100
#define NUM_THREADS 4

typedef struct {
    int x, y;
    int id;
} Point;

void *runner(void *arg) {
    Point *p = (Point *) arg;
    int x = p->x;
    int y = p->y;
    int id = p->id;

    for (int i = 0; i < 1000000; i++) {
        x += id;
        y += id;
    }

    printf("Thread %d finished with result: (%d, %d)\n", id, x, y);
    return NULL;
}

int main() {
    srand(time(NULL));

    Point points[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        points[i].x = rand() % HEIGHT;
        points[i].y = rand() % WIDTH;
        points[i].id = i;
    }

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &points[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}