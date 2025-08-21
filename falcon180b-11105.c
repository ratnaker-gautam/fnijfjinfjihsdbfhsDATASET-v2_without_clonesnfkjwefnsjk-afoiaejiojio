//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define N 5
#define WAIT 3
#define THINK 5

int g_disks = N;
int g_src = 0;
int g_dest = 2;
int g_spare = 1;

sem_t g_mutex;
sem_t g_sem;

void init() {
    sem_init(&g_mutex, 0, 1);
    sem_init(&g_sem, 0, 0);
}

void move_disk(int from, int to, int spare) {
    printf("Move disk %d from rod %d to rod %d\n", g_disks, from, to);
    printf("Spare rod is %d\n", spare);
    g_disks--;
    if (g_disks == 0) {
        printf("All disks have been moved to rod %d\n", to);
        exit(0);
    }
}

void think() {
    sleep(THINK);
}

void move_disk_thread(void *arg) {
    int from = *(int *) arg;
    int to = g_dest;
    int spare = g_spare;

    sem_wait(&g_mutex);

    move_disk(from, to, spare);

    sem_post(&g_mutex);
    sem_wait(&g_sem);

    think();

    sem_post(&g_sem);
}

int main(int argc, char **argv) {
    pthread_t thread_id[N];
    int i;

    init();

    for (i = 0; i < N; i++) {
        pthread_create(&thread_id[i], NULL, move_disk_thread, (void *) &i);
    }

    for (i = 0; i < N; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}