//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_TOWERS 3
#define NUM_DISKS 5

int towers[NUM_TOWERS][NUM_DISKS];
int top_tower[NUM_TOWERS] = {0, 0, 0};

pthread_mutex_t tower_mutexes[NUM_TOWERS];
pthread_cond_t tower_conds[NUM_TOWERS];

void move_disk(int from, int to) {
    pthread_mutex_lock(&tower_mutexes[from]);
    pthread_mutex_lock(&tower_mutexes[to]);

    while (top_tower[from] == 0 || top_tower[to] == NUM_DISKS) {
        pthread_cond_wait(&tower_conds[from], &tower_mutexes[from]);
    }

    towers[to][top_tower[to]] = towers[from][top_tower[from] - 1];
    top_tower[from]--;
    top_tower[to]++;

    pthread_cond_broadcast(&tower_conds[to]);
    pthread_mutex_unlock(&tower_mutexes[to]);
    pthread_mutex_unlock(&tower_mutexes[from]);
}

void *tower_thread(void *arg) {
    int tower = (int) arg;

    while (top_tower[tower] < NUM_DISKS) {
        if (top_tower[tower] == 0) {
            pthread_cond_broadcast(&tower_conds[tower]);
        } else {
            int next_tower = (tower + 1) % NUM_TOWERS;
            move_disk(tower, next_tower);
        }
    }

    return NULL;
}

int main() {
    int i, j;

    for (i = 0; i < NUM_TOWERS; i++) {
        pthread_mutex_init(&tower_mutexes[i], NULL);
        pthread_cond_init(&tower_conds[i], NULL);
    }

    for (i = 0; i < NUM_TOWERS; i++) {
        top_tower[i] = 0;
        for (j = 0; j < NUM_DISKS; j++) {
            towers[i][j] = 0;
        }
    }

    towers[0][0] = 1;
    top_tower[0] = 1;

    pthread_t threads[NUM_TOWERS];
    for (i = 0; i < NUM_TOWERS; i++) {
        pthread_create(&threads[i], NULL, tower_thread, (void *) i);
    }

    for (i = 0; i < NUM_TOWERS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_TOWERS; i++) {
        pthread_mutex_destroy(&tower_mutexes[i]);
        pthread_cond_destroy(&tower_conds[i]);
    }

    return 0;
}