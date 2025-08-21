//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX 10

int disks = 4;
int source = 0;
int target = 2;
int auxiliary = 1;

void move_disk(int disk, int source, int target, int auxiliary);

sem_t mutex;
sem_t full;
sem_t empty;

void init() {
    sem_init(&mutex, 0, 1);
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, MAX);
}

void move_disk(int disk, int source, int target, int auxiliary) {
    printf("Move disk %d from %d to %d\n", disk, source, target);
    sleep(1);
    if (disk == 1) {
        printf("Disk 1 moved\n");
        return;
    }
    move_disk(disk - 1, source, auxiliary, target);
    printf("Disk %d moved to %d\n", disk, target);
    sleep(1);
    move_disk(disk - 1, auxiliary, target, source);
}

void* thread_func(void* arg) {
    int i;
    for (i = 1; i <= disks; i++) {
        sem_wait(&empty);
        printf("Thread %ld is moving disk %d\n", (long)pthread_self(), i);
        move_disk(i, source, target, auxiliary);
        sem_post(&full);
        sleep(1);
    }
    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX];

    init();

    for (i = 0; i < MAX; i++) {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    for (i = 0; i < MAX; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}