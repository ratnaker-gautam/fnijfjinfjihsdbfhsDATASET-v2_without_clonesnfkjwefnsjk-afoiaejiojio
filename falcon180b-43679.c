//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define DELAY 50

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *move_robot(void *arg) {
    int id = *(int *) arg;
    int x = 0, y = 0;
    int direction = 1;
    int speed = 10;

    while (1) {
        pthread_mutex_lock(&mutex);
        if (direction == 1) {
            x += speed;
        } else {
            x -= speed;
        }
        if (x >= 100) {
            direction = -1;
        } else if (x <= 0) {
            direction = 1;
        }
        pthread_mutex_unlock(&mutex);

        usleep(DELAY * 1000);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, move_robot, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}