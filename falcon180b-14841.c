//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_ROOMS 3
#define MAX_LIGHTS 5
#define MAX_THREADS 10

typedef struct {
    int room_id;
    int light_id;
    int level;
} light_t;

typedef struct {
    int id;
    pthread_t thread_id;
    sem_t sem;
} thread_data_t;

light_t lights[NUM_ROOMS][MAX_LIGHTS];
thread_data_t threads[MAX_THREADS];

sem_t global_sem;

void init_lights() {
    int i, j;

    for (i = 0; i < NUM_ROOMS; i++) {
        for (j = 0; j < MAX_LIGHTS; j++) {
            lights[i][j].room_id = i;
            lights[i][j].light_id = j;
            lights[i][j].level = 0;
        }
    }
}

void *light_thread(void *arg) {
    int i, j;
    thread_data_t *data = (thread_data_t *) arg;
    light_t *light = &lights[data->id][0];

    for (i = 0; i < MAX_LIGHTS; i++) {
        for (j = 0; j < 10; j++) {
            light->level = (light->level + 1) % 3;
            printf("Light %d in room %d is at level %d\n", light->light_id, light->room_id, light->level);
            sem_post(&global_sem);
            sem_wait(&data->sem);
        }
    }

    return NULL;
}

int main() {
    int i, j;

    sem_init(&global_sem, 0, 0);

    init_lights();

    for (i = 0; i < MAX_THREADS; i++) {
        threads[i].id = i;
        sem_init(&threads[i].sem, 0, 0);
        pthread_create(&threads[i].thread_id, NULL, light_thread, &threads[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i].thread_id, NULL);
    }

    return 0;
}